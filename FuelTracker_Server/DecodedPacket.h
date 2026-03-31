#pragma once
#include <cstdint>

// ============================================================
//  DecodedPacket.h  -  Deserialized telemetry packet
// ============================================================

struct DecodedPacket {
    uint32_t planeID;
    double   timestamp;
    float    fuelRemaining;
};
