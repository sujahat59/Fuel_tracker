#pragma once
#include <string>
#include <cstdint>

// ============================================================
//  ConsoleLogger.h
//  Thread-safe timestamped console output for all modules.
// ============================================================

class ConsoleLogger {
public:
    static void log(const std::string& message);
    static void logConnection(uint32_t planeID, const std::string& clientIP);
    static void logDisconnection(uint32_t planeID, double flightAvg, double lifetimeAvg);
    static void logLiveUpdate(uint32_t planeID, double currentAvg, int packetCount);
    static void logError(const std::string& context, int errorCode);
};
