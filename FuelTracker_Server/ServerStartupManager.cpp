#include "ServerStartupManager.h"
#include "ConsoleLogger.h"
#include <iostream>
#include <cstdlib>
#include <winsock2.h>
#include <ws2tcpip.h>

// ============================================================
//  ServerStartupManager.cpp
// ============================================================

ServerConfig ServerStartupManager::initialize(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "[ServerStartupManager] Usage: Server.exe <Port>\n";
        std::cerr << "  Example: Server.exe 9000\n";
        std::exit(EXIT_FAILURE);
    }

    ServerConfig config;
    config.port = static_cast<uint16_t>(std::atoi(argv[1]));

    if (config.port == 0) {
        std::cerr << "[ServerStartupManager] ERROR: Invalid port '" << argv[1] << "'\n";
        std::exit(EXIT_FAILURE);
    }

    // Initialize Winsock 2.2
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "[ServerStartupManager] ERROR: WSAStartup failed: " << result << "\n";
        std::exit(EXIT_FAILURE);
    }

    std::cout << "========================================\n";
    std::cout << "  Aircraft Telemetry Server\n";
    std::cout << "  CSCN73060 - Group Project 2\n";
    std::cout << "========================================\n\n";
    ConsoleLogger::log("Server starting on port " + std::to_string(config.port) + "...");

    return config;
}

void ServerStartupManager::shutdown() {
    WSACleanup();
    ConsoleLogger::log("Server shut down. Winsock cleaned up.");
}
