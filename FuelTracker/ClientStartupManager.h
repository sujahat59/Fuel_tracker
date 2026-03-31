#pragma once
#include "ClientConfig.h"

// ============================================================
//  ClientStartupManager.h
//  Parses args, initializes Winsock, returns ClientConfig.
//  PlaneID is left as 0 here — filled in by ConnectionManager
//  after the server sends it.
// ============================================================

class ClientStartupManager {
public:
    // Returns a populated ClientConfig or exits the process on error.
    static ClientConfig initialize(int argc, char* argv[]);

    // Cleans up Winsock. Call once at process exit.
    static void shutdown();
};
