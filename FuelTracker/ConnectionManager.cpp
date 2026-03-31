#include "ConnectionManager.h"
#include <iostream>
#include <cstdlib>
#include <winsock2.h>
#include <ws2tcpip.h>

// ============================================================
//  ConnectionManager.cpp
// ============================================================

SOCKET ConnectionManager::connectToServer(ClientConfig& config) {
    // ── 1. Create TCP socket ─────────────────────────────────
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        std::cerr << "[ConnectionManager] ERROR: socket() failed: " << WSAGetLastError() << "\n";
        std::exit(EXIT_FAILURE);
    }

    // ── 2. Build server address struct ──────────────────────
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port   = htons(config.serverPort);

    if (inet_pton(AF_INET, config.serverIP.c_str(), &serverAddr.sin_addr) != 1) {
        std::cerr << "[ConnectionManager] ERROR: Invalid IP address '" << config.serverIP << "'\n";
        closesocket(sock);
        std::exit(EXIT_FAILURE);
    }

    // ── 3. Set non-blocking mode for connect with timeout ────
    u_long nonBlocking = 1;
    ioctlsocket(sock, FIONBIO, &nonBlocking);

    // ── 4. Initiate connect (will return WSAEWOULDBLOCK — expected) ──
    int res = connect(sock, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr));
    if (res == SOCKET_ERROR) {
        int err = WSAGetLastError();
        if (err != WSAEWOULDBLOCK) {
            std::cerr << "[ConnectionManager] ERROR: connect() failed immediately: " << err << "\n";
            closesocket(sock);
            std::exit(EXIT_FAILURE);
        }
    }

    // ── 5. Use select() to wait up to 10 seconds ─────────────
    fd_set writeSet;
    FD_ZERO(&writeSet);
    FD_SET(sock, &writeSet);

    timeval timeout{};
    timeout.tv_sec  = 10;
    timeout.tv_usec = 0;

    int selectResult = select(0, nullptr, &writeSet, nullptr, &timeout);

    if (selectResult == 0) {
        std::cerr << "[ConnectionManager] ERROR: Connection timed out after 10 seconds. Server unreachable.\n";
        closesocket(sock);
        std::exit(EXIT_FAILURE);
    }
    if (selectResult == SOCKET_ERROR) {
        std::cerr << "[ConnectionManager] ERROR: select() failed: " << WSAGetLastError() << "\n";
        closesocket(sock);
        std::exit(EXIT_FAILURE);
    }

    // ── 6. Verify connection actually succeeded ──────────────
    int       sockErr    = 0;
    int       sockErrLen = sizeof(sockErr);
    getsockopt(sock, SOL_SOCKET, SO_ERROR,
               reinterpret_cast<char*>(&sockErr), &sockErrLen);
    if (sockErr != 0) {
        std::cerr << "[ConnectionManager] ERROR: Connection failed (SO_ERROR): " << sockErr << "\n";
        closesocket(sock);
        std::exit(EXIT_FAILURE);
    }

    // ── 7. Restore blocking mode ─────────────────────────────
    u_long blocking = 0;
    ioctlsocket(sock, FIONBIO, &blocking);

    // ── 8. Receive PlaneID from server (first 4 bytes) ───────
    uint32_t netPlaneID = 0;
    int      bytesRecv  = recv(sock, reinterpret_cast<char*>(&netPlaneID), sizeof(netPlaneID), MSG_WAITALL);
    if (bytesRecv != sizeof(netPlaneID)) {
        std::cerr << "[ConnectionManager] ERROR: Failed to receive PlaneID from server.\n";
        closesocket(sock);
        std::exit(EXIT_FAILURE);
    }
    config.planeID = ntohl(netPlaneID);

    std::cout << "[ConnectionManager] Connected to " << config.serverIP
              << ":" << config.serverPort
              << "  |  Assigned Plane ID: " << config.planeID << "\n";

    return sock;
}

void ConnectionManager::disconnect(SOCKET sock) {
    shutdown(sock, SD_SEND);
    closesocket(sock);
    std::cout << "[ConnectionManager] Disconnected from server.\n";
}
