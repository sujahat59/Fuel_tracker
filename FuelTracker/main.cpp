#include "ClientStartupManager.h"
#include "ConnectionManager.h"
#include "TelemetryFileReader.h"
#include "TransmissionController.h"
#include <iostream>

// ============================================================
//  main.cpp  -  Client entry point
//
//  Usage: Client.exe <ServerIP> <Port> <TelemetryFile>
//  Example: Client.exe 192.168.1.10 9000 katl-kefd-B737-700.txt
// ============================================================

int main(int argc, char* argv[]) {
    std::cout << "========================================\n";
    std::cout << "  Aircraft Telemetry Client\n";
    std::cout << "  CSCN73060 - Group Project 2\n";
    std::cout << "========================================\n\n";

    // ── 1. Initialize: parse args + setup Winsock ────────────
    ClientConfig config = ClientStartupManager::initialize(argc, argv);

    // ── 2. Connect to server + receive Plane ID ──────────────
    SOCKET sock = ConnectionManager::connectToServer(config);

    // ── 3. Open telemetry file ───────────────────────────────
    TelemetryFileReader reader(config.filePath);

    // ── 4. Transmit all records, then disconnect ─────────────
    int sent = TransmissionController::transmit(sock, reader, config);

    std::cout << "\n[Main] Flight complete for Plane ID " << config.planeID
              << ". Total packets sent: " << sent << "\n";

    // ── 5. Clean up Winsock ──────────────────────────────────
    ClientStartupManager::shutdown();

    return EXIT_SUCCESS;
}
