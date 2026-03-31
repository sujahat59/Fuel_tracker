#include "ConnectionListener.h"
#include "WorkerThread.h"
#include "ConsoleLogger.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <atomic>
#include <string>

// ============================================================
//  ConnectionListener.cpp
// ============================================================

void ConnectionListener::run(const ServerConfig& config,
                              FuelCalculator&    calculator,
                              PlaneDataStore&    dataStore) {

    // Atomic counter — guarantees unique PlaneIDs across threads
    static std::atomic<uint32_t> nextPlaneID{ 1 };

    // ── Create listening socket ───────────────────────────────
    SOCKET listenSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSock == INVALID_SOCKET) {
        ConsoleLogger::logError("ConnectionListener::socket", WSAGetLastError());
        return;
    }

    // ── SO_REUSEADDR: allow fast restarts ────────────────────
    int optVal = 1;
    setsockopt(listenSock, SOL_SOCKET, SO_REUSEADDR,
               reinterpret_cast<const char*>(&optVal), sizeof(optVal));

    // ── Bind to port ─────────────────────────────────────────
    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_port        = htons(config.port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listenSock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR) {
        ConsoleLogger::logError("ConnectionListener::bind", WSAGetLastError());
        closesocket(listenSock);
        return;
    }

    // ── Listen ───────────────────────────────────────────────
    if (listen(listenSock, SOMAXCONN) == SOCKET_ERROR) {
        ConsoleLogger::logError("ConnectionListener::listen", WSAGetLastError());
        closesocket(listenSock);
        return;
    }

    ConsoleLogger::log("Server listening on port " +
                       std::to_string(config.port) +
                       ". Waiting for connections...");

    // ── Accept loop ───────────────────────────────────────────
    while (true) {
        sockaddr_in clientAddr{};
        int         addrLen = sizeof(clientAddr);

        SOCKET clientSock = accept(listenSock,
                                   reinterpret_cast<sockaddr*>(&clientAddr),
                                   &addrLen);

        if (clientSock == INVALID_SOCKET) {
            int err = WSAGetLastError();
            if (err == WSAEINTR || err == WSAENOTSOCK) break; // Server shutting down
            ConsoleLogger::logError("ConnectionListener::accept", err);
            continue;
        }

        // Extract client IP
        char ipStr[INET_ADDRSTRLEN] = {};
        inet_ntop(AF_INET, &clientAddr.sin_addr, ipStr, INET_ADDRSTRLEN);

        // Assign unique PlaneID
        uint32_t planeID = nextPlaneID.fetch_add(1);

        ConsoleLogger::log("New connection from " + std::string(ipStr) +
                           " — assigning Plane ID " + std::to_string(planeID));

        // Build args and spawn detached worker thread
        WorkerArgs args;
        args.clientSock = clientSock;
        args.planeID    = planeID;
        args.clientIP   = std::string(ipStr);
        args.calculator = &calculator;
        args.dataStore  = &dataStore;

        std::thread(workerThreadFunc, args).detach();
    }

    closesocket(listenSock);
}
