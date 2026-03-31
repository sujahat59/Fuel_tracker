#include "PacketParser.h"
#include <cstring>
#include <winsock2.h>

// ============================================================
//  PacketParser.cpp
//
//  Packet layout (network byte order):
//    [0 -  3]  PlaneID       uint32_t
//    [4 - 11]  Timestamp     double
//    [12- 15]  FuelRemaining float
// ============================================================

// Portable 64-bit network-to-host swap
static uint64_t ntohll_portable(uint64_t value) {
    static const int one = 1;
    if (*reinterpret_cast<const char*>(&one) == 0) {
        return value; // Already big-endian
    }
    uint64_t result = 0;
    for (int i = 0; i < 8; i++) {
        result = (result << 8) | (value & 0xFF);
        value >>= 8;
    }
    return result;
}

DecodedPacket PacketParser::parse(const char buf[PACKET_SIZE]) {
    DecodedPacket pkt{};

    // ── PlaneID ──────────────────────────────────────────────
    uint32_t netPlaneID = 0;
    std::memcpy(&netPlaneID, buf, 4);
    pkt.planeID = ntohl(netPlaneID);

    // ── Timestamp ────────────────────────────────────────────
    uint64_t netTimestamp = 0;
    std::memcpy(&netTimestamp, buf + 4, 8);
    uint64_t hostTimestamp = ntohll_portable(netTimestamp);
    std::memcpy(&pkt.timestamp, &hostTimestamp, sizeof(double));

    // ── FuelRemaining ────────────────────────────────────────
    uint32_t netFuel = 0;
    std::memcpy(&netFuel, buf + 12, 4);
    uint32_t hostFuel = ntohl(netFuel);
    std::memcpy(&pkt.fuelRemaining, &hostFuel, sizeof(float));

    return pkt;
}
