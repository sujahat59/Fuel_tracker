#pragma once
#include "FuelCalculator.h"
#include "PlaneDataStore.h"
#include <cstdint>
#include <string>
#include <winsock2.h>

// ============================================================
//  WorkerThread.h
//  Entry point for each per-client dedicated thread.
//  Receives packets, drives FuelCalculator + PlaneDataStore.
// ============================================================

struct WorkerArgs {
    SOCKET        clientSock;
    uint32_t      planeID;
    std::string   clientIP;
    FuelCalculator* calculator;   // shared across all threads
    PlaneDataStore* dataStore;    // shared across all threads
};

// Free function — launched as std::thread entry point
void workerThreadFunc(WorkerArgs args);
