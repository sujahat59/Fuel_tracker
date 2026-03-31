#pragma once
#include <cstdint>

// ============================================================
//  Protocol.h  -  Shared packet definition (Client & Server)
// ============================================================
//  Fixed-length binary packet: 16 bytes total
//
//  Byte layout (network byte order):
//    [0  - 3 ]  PlaneID       uint32_t   4 bytes
//    [4  - 11]  Timestamp     double     8 bytes
//    [12 - 15]  FuelRemaining float      4 bytes
// ============================================================

constexpr int PACKET_SIZE = 16;

#pragma pack(push, 1)
struct TelemetryPacket {
    uint32_t planeID;       // Unique aircraft identifier
    double   timestamp;     // Seconds since flight start
    float    fuelRemaining; // Gallons of fuel remaining
};
#pragma pack(pop)
