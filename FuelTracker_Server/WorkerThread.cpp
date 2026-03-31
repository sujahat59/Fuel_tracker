#include "WorkerThread.h"
#include "PacketParser.h"
#include "ConsoleLogger.h"
#include "Protocol.h"
#include <winsock2.h>

// ============================================================
//  WorkerThread.cpp
//  Runs in a dedicated std::thread per connected client.
// ============================================================

// How often to print a live update to console (every N packets)
constexpr int LIVE_UPDATE_INTERVAL = 100;

void workerThreadFunc(WorkerArgs args) {
    SOCKET          sock       = args.clientSock;
    uint32_t        planeID    = args.planeID;
    FuelCalculator* calculator = args.calculator;
    PlaneDataStore* dataStore  = args.dataStore;

    ConsoleLogger::logConnection(planeID, args.clientIP);

    // ── Send assigned PlaneID to client (first message) ──────
    uint32_t netPlaneID = htonl(planeID);
    int sent = send(sock, reinterpret_cast<char*>(&netPlaneID), sizeof(netPlaneID), 0);
    if (sent == SOCKET_ERROR) {
        ConsoleLogger::logError("WorkerThread::sendPlaneID", WSAGetLastError());
        closesocket(sock);
        return;
    }

    // ── Packet receive loop ───────────────────────────────────
    char buf[PACKET_SIZE];
    int  packetCount = 0;

    while (true) {
        // MSG_WAITALL: block until exactly PACKET_SIZE bytes received
        int bytesRecv = recv(sock, buf, PACKET_SIZE, MSG_WAITALL);

        if (bytesRecv == 0) {
            // Client closed connection cleanly
            break;
        }
        if (bytesRecv == SOCKET_ERROR || bytesRecv < PACKET_SIZE) {
            ConsoleLogger::logError("WorkerThread::recv", WSAGetLastError());
            break;
        }

        // Parse the 16-byte packet
        DecodedPacket pkt = PacketParser::parse(buf);

        // Update fuel calculator
        calculator->update(pkt.planeID, pkt.timestamp, pkt.fuelRemaining);
        packetCount++;

        // Live update every N packets
        if (packetCount % LIVE_UPDATE_INTERVAL == 0) {
            double currentAvg = calculator->getCurrentAvg(planeID);
            ConsoleLogger::logLiveUpdate(planeID, currentAvg, packetCount);
        }
    }

    // ── Flight ended — finalize and store ────────────────────
    double flightAvg   = calculator->finalize(planeID);
    dataStore->storeFlight(planeID, flightAvg, packetCount);
    double lifetimeAvg = dataStore->getLifetimeAvg(planeID);

    ConsoleLogger::logDisconnection(planeID, flightAvg, lifetimeAvg);

    // ── Clean up socket ───────────────────────────────────────
    closesocket(sock);
}
