#pragma once
#include <cstdint>
#include <unordered_map>
#include <mutex>

// ============================================================
//  FuelCalculator.h
//  Thread-safe per-aircraft running fuel consumption tracker.
// ============================================================

struct PlaneState {
    double prevTimestamp    = -1.0;
    float  prevFuel         = -1.0f;
    double totalConsumption =  0.0;  // gallons burned total
    double totalTime        =  0.0;  // seconds elapsed total
    int    packetCount      =  0;
};

class FuelCalculator {
public:
    // Update running average with a new telemetry reading.
    void update(uint32_t planeID, double timestamp, float fuelRemaining);

    // Get current running average in gal/hr (for live display).
    double getCurrentAvg(uint32_t planeID);

    // Finalize flight: compute final avg, remove state, return avg.
    double finalize(uint32_t planeID);

    // Get packet count for a plane.
    int getPacketCount(uint32_t planeID);

private:
    std::unordered_map<uint32_t, PlaneState> m_planeMap;
    std::mutex                               m_mutex;
};
