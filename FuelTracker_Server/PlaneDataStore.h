#pragma once
#include <cstdint>
#include <mutex>
#include <string>
#include "sqlite3.h"

// ============================================================
//  PlaneDataStore.h
//  SQLite-backed persistent flight record storage.
//  Thread-safe via mutex.
// ============================================================

class PlaneDataStore {
public:
    PlaneDataStore();
    ~PlaneDataStore();

    // Open (or create) the database. Call once at server startup.
    bool open(const std::string& dbPath = "telemetry.db");

    // Store a completed flight record.
    void storeFlight(uint32_t planeID, double avgFuelConsumption, int packetCount);

    // Get lifetime average fuel consumption for a plane (across all flights).
    double getLifetimeAvg(uint32_t planeID);

    // Close the database. Called at server shutdown.
    void close();

private:
    sqlite3*   m_db = nullptr;
    std::mutex m_mutex;

    void createTableIfNotExists();
};
