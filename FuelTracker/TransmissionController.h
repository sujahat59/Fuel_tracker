#pragma once
#include "TelemetryFileReader.h"
#include "PacketBuilder.h"
#include "ClientConfig.h"
#include <winsock2.h>

// ============================================================
//  TransmissionController.h
//
//  Two-thread producer-consumer design (CLT-N-003):
//    Reader Thread  → reads validated records into queue
//    Sender Thread  → pops records, builds + sends packets
// ============================================================

class TransmissionController {
public:
    // Runs both threads to completion, then signals disconnect.
    // Returns total packets successfully sent.
    static int transmit(SOCKET sock,
                        TelemetryFileReader& reader,
                        const ClientConfig& config);
};
