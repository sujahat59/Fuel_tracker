#pragma once
#include "ServerConfig.h"

// ============================================================
//  ServerStartupManager.h
//  Parses args, initializes Winsock, returns ServerConfig.
// ============================================================

class ServerStartupManager {
public:
    static ServerConfig initialize(int argc, char* argv[]);
    static void         shutdown();
};
