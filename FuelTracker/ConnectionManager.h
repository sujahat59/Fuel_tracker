#pragma once
#include "ClientConfig.h"
#include <winsock2.h>

// ============================================================
//  ConnectionManager.h
//  Manages the full TCP socket lifecycle:
//    connect (with 10s timeout) -> receive PlaneID -> disconnect
// ============================================================

class ConnectionManager {
public:
    // Connect to server, receive PlaneID, update config.planeID.
    // Returns the active SOCKET or exits on failure.
    static SOCKET connectToServer(ClientConfig& config);

    // Graceful shutdown: shutdown + closesocket.
    static void disconnect(SOCKET sock);
};
