#include "TransmissionController.h"
#include "ConnectionManager.h"
#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <winsock2.h>

// ============================================================
//  TransmissionController.cpp
// ============================================================

int TransmissionController::transmit(SOCKET sock,
                                     TelemetryFileReader& reader,
                                     const ClientConfig& config) {

    // ── Shared state between reader and sender threads ───────
    std::queue<TelemetryRecord> recordQueue;
    std::mutex                  queueMutex;
    std::condition_variable     queueCV;
    bool                        doneReading = false;

    std::atomic<int>  packetsSent{0};
    std::atomic<bool> sendError{false};

    // ── Reader Thread ─────────────────────────────────────────
    // Reads validated records from file and pushes into queue.
    std::thread readerThread([&]() {
        TelemetryRecord rec;
        while (reader.getNextRecord(rec)) {
            {
                std::lock_guard<std::mutex> lock(queueMutex);
                recordQueue.push(rec);
            }
            queueCV.notify_one();

            // Stop producing if sender hit a socket error
            if (sendError.load()) break;
        }

        // Signal EOF to sender thread
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            doneReading = true;
        }
        queueCV.notify_all();
    });

    // ── Sender Thread ─────────────────────────────────────────
    // Pops records, builds 16-byte packets, sends over TCP.
    std::thread senderThread([&]() {
        while (true) {
            TelemetryRecord rec;

            // Wait for a record or EOF signal
            {
                std::unique_lock<std::mutex> lock(queueMutex);
                queueCV.wait(lock, [&]() {
                    return !recordQueue.empty() || doneReading;
                });

                if (recordQueue.empty() && doneReading) break; // All done
                if (recordQueue.empty()) continue;             // Spurious wakeup

                rec = recordQueue.front();
                recordQueue.pop();
            }

            // Build packet
            auto packet = PacketBuilder::buildPacket(config.planeID, rec);

            // Send full 16 bytes (handle partial sends)
            int       totalSent = 0;
            const int TARGET    = PACKET_SIZE;
            while (totalSent < TARGET) {
                int sent = send(sock,
                                packet.data() + totalSent,
                                TARGET - totalSent,
                                0);
                if (sent == SOCKET_ERROR) {
                    std::cerr << "[TransmissionController] ERROR: send() failed: "
                              << WSAGetLastError() << "\n";
                    sendError.store(true);
                    return;
                }
                totalSent += sent;
            }
            packetsSent++;
        }
    });

    // ── Wait for both threads ─────────────────────────────────
    readerThread.join();
    senderThread.join();

    int total = packetsSent.load();
    std::cout << "[TransmissionController] Transmission complete. "
              << total << " packets sent.\n";

    // ── Graceful disconnect ───────────────────────────────────
    ConnectionManager::disconnect(sock);

    return total;
}
