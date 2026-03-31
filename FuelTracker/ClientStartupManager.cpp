#include "ClientStartupManager.h"
#include <iostream>
#include <cstdlib>
#include <winsock2.h>
#include <ws2tcpip.h>

// ============================================================
//  ClientStartupManager.cpp
// ============================================================

ClientConfig ClientStartupManager::initialize(int argc, char* argv[]) {
    // ── 1. Validate command-line arguments ──────────────────
    if (argc < 4) {
        std::cerr << "[ClientStartupManager] Usage: Client.exe <ServerIP> <Port> <TelemetryFile>\n";
        std::cerr << "  Example: Client.exe 192.168.1.10 9000 katl-kefd-B737-700.txt\n";
        std::exit(EXIT_FAILURE);
    }

    ClientConfig config;
    config.serverIP   = argv[1];
    config.serverPort = static_cast<uint16_t>(std::atoi(argv[2]));
    config.filePath   = argv[3];

    if (config.serverPort == 0) {
        std::cerr << "[ClientStartupManager] ERROR: Invalid port number '" << argv[2] << "'\n";
        std::exit(EXIT_FAILURE);
    }

    // ── 2. Initialize Winsock 2.2 ───────────────────────────
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "[ClientStartupManager] ERROR: WSAStartup failed with code " << result << "\n";
        std::exit(EXIT_FAILURE);
    }

    std::cout << "[ClientStartupManager] Winsock initialized.\n";
    std::cout << "[ClientStartupManager] Target server: " << config.serverIP
              << ":" << config.serverPort << "\n";
    std::cout << "[ClientStartupManager] Telemetry file: " << config.filePath << "\n";

    // PlaneID = 0 for now; ConnectionManager will receive it from the server
    return config;
}

void ClientStartupManager::shutdown() {
    WSACleanup();
    std::cout << "[ClientStartupManager] Winsock cleaned up.\n";
}
