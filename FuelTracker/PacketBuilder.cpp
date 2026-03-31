#include "PacketBuilder.h"
#include <cstring>
#include <winsock2.h>

// ============================================================
//  PacketBuilder.cpp
//
//  Packet layout (all values in network byte order):
//    [0 -  3]  PlaneID       uint32_t  htonl()
//    [4 - 11]  Timestamp     double    byte-swap via uint64_t
//    [12- 15]  FuelRemaining float     byte-swap via uint32_t
// ============================================================

// Portable 64-bit host-to-network byte swap
static uint64_t htonll_portable(uint64_t value) {
    // Check if we are already big-endian
    static const int one = 1;
    if (*reinterpret_cast<const char*>(&one) == 0) {
        return value; // Already big-endian (network order)
    }
    // Little-endian: swap bytes
    uint64_t result = 0;
    for (int i = 0; i < 8; i++) {
        result = (result << 8) | (value & 0xFF);
        value >>= 8;
    }
    return result;
}

std::array<char, PACKET_SIZE> PacketBuilder::buildPacket(uint32_t planeID,
                                                          const TelemetryRecord& record) {
    std::array<char, PACKET_SIZE> buf{};

    // ── PlaneID: uint32_t → network order ───────────────────
    uint32_t netPlaneID = htonl(planeID);
    std::memcpy(buf.data(), &netPlaneID, 4);

    // ── Timestamp: double → uint64_t → network order ────────
    uint64_t rawTimestamp = 0;
    std::memcpy(&rawTimestamp, &record.timestamp, sizeof(double));
    uint64_t netTimestamp = htonll_portable(rawTimestamp);
    std::memcpy(buf.data() + 4, &netTimestamp, 8);

    // ── FuelRemaining: float → uint32_t → network order ─────
    uint32_t rawFuel = 0;
    std::memcpy(&rawFuel, &record.fuelRemaining, sizeof(float));
    uint32_t netFuel = htonl(rawFuel);
    std::memcpy(buf.data() + 12, &netFuel, 4);

    return buf;
}
