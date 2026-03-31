#pragma once
#include "DecodedPacket.h"
#include "Protocol.h"

// ============================================================
//  PacketParser.h
//  Stateless: deserializes a 16-byte network buffer into
//  a typed DecodedPacket with host byte order values.
// ============================================================

class PacketParser {
public:
    static DecodedPacket parse(const char buf[PACKET_SIZE]);
};
