#pragma once
#include <string>
#include <cstdint>

// ============================================================
//  ClientConfig.h  -  Shared configuration struct
// ============================================================

struct ClientConfig {
    std::string serverIP;
    uint16_t    serverPort = 0;
    std::string filePath;
    uint32_t    planeID    = 0;  // Assigned by server after connect
};
