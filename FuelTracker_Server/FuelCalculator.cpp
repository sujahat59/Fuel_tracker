#include "FuelCalculator.h"
#include <mutex>

// ============================================================
//  FuelCalculator.cpp
// ============================================================

void FuelCalculator::update(uint32_t planeID, double timestamp, float fuelRemaining) {
    std::lock_guard<std::mutex> lock(m_mutex);

    PlaneState& state = m_planeMap[planeID]; // creates if not exists

    if (state.packetCount == 0) {
        // First packet — initialize baseline
        state.prevTimestamp = timestamp;
        state.prevFuel      = fuelRemaining;
        state.packetCount   = 1;
        return;
    }

    double deltaTime = timestamp - state.prevTimestamp;
    float  deltaFuel = state.prevFuel - fuelRemaining;

    if (deltaTime > 0.0 && deltaFuel >= 0.0f) {
        state.totalConsumption += static_cast<double>(deltaFuel);
        state.totalTime        += deltaTime;
    }

    state.prevTimestamp = timestamp;
    state.prevFuel      = fuelRemaining;
    state.packetCount++;
}

double FuelCalculator::getCurrentAvg(uint32_t planeID) {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto it = m_planeMap.find(planeID);
    if (it == m_planeMap.end()) return 0.0;

    const PlaneState& state = it->second;
    if (state.totalTime <= 0.0) return 0.0;

    // Convert totalTime from seconds to hours for gal/hr
    return state.totalConsumption / (state.totalTime / 3600.0);
}

double FuelCalculator::finalize(uint32_t planeID) {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto it = m_planeMap.find(planeID);
    if (it == m_planeMap.end()) return 0.0;

    const PlaneState& state = it->second;
    double finalAvg = 0.0;

    if (state.totalTime > 0.0) {
        finalAvg = state.totalConsumption / (state.totalTime / 3600.0);
    }

    m_planeMap.erase(it); // free memory
    return finalAvg;
}

int FuelCalculator::getPacketCount(uint32_t planeID) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_planeMap.find(planeID);
    if (it == m_planeMap.end()) return 0;
    return it->second.packetCount;
}
