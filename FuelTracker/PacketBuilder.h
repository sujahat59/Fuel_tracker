#pragma once
#include "TelemetryRecord.h"
#include "Protocol.h"
#include <array>
#include <cstdint>

// ============================================================
//  PacketBuilder.h
//  Serializes PlaneID + TelemetryRecord into a 16-byte
//  network-order binary packet.
// ============================================================

class PacketBuilder {
public:
    // Returns a 16-byte buffer ready for send().
    static std::array<char, PACKET_SIZE> buildPacket(uint32_t planeID,
                                                      const TelemetryRecord& record);
};
