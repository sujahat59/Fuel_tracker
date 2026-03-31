#pragma once
#include "ServerConfig.h"
#include "FuelCalculator.h"
#include "PlaneDataStore.h"
#include <winsock2.h>

// ============================================================
//  ConnectionListener.h
//  Main accept loop — spawns a WorkerThread per connection.
//  Uses std::atomic<uint32_t> to assign unique PlaneIDs.
// ============================================================

class ConnectionListener {
public:
    // Blocks forever, accepting connections and spawning threads.
    static void run(const ServerConfig& config,
                    FuelCalculator&    calculator,
                    PlaneDataStore&    dataStore);
};
