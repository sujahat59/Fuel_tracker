#include "ConsoleLogger.h"
#include <iostream>
#include <mutex>
#include <sstream>
#include <iomanip>
#include <ctime>

// ============================================================
//  ConsoleLogger.cpp
// ============================================================

static std::mutex logMutex;

static std::string currentTime() {
    std::time_t now = std::time(nullptr);
    std::tm     tm{};
    localtime_s(&tm, &now);
    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(2) << tm.tm_hour << ":"
        << std::setw(2) << tm.tm_min  << ":"
        << std::setw(2) << tm.tm_sec;
    return oss.str();
}

void ConsoleLogger::log(const std::string& message) {
    std::lock_guard<std::mutex> lock(logMutex);
    std::cout << "[" << currentTime() << "] " << message << "\n";
}

void ConsoleLogger::logConnection(uint32_t planeID, const std::string& clientIP) {
    std::lock_guard<std::mutex> lock(logMutex);
    std::cout << "[" << currentTime() << "] "
              << "Plane " << planeID << " connected from " << clientIP << "\n";
}

void ConsoleLogger::logDisconnection(uint32_t planeID, double flightAvg, double lifetimeAvg) {
    std::lock_guard<std::mutex> lock(logMutex);
    std::cout << "[" << currentTime() << "] "
              << "Plane " << planeID << " disconnected. "
              << "Flight avg: " << std::fixed << std::setprecision(2) << flightAvg << " gal/hr  |  "
              << "Lifetime avg: " << std::fixed << std::setprecision(2) << lifetimeAvg << " gal/hr\n";
}

void ConsoleLogger::logLiveUpdate(uint32_t planeID, double currentAvg, int packetCount) {
    std::lock_guard<std::mutex> lock(logMutex);
    std::cout << "[" << currentTime() << "] "
              << "Plane " << planeID
              << "  |  Packets: " << packetCount
              << "  |  Current avg: " << std::fixed << std::setprecision(2) << currentAvg << " gal/hr\n";
}

void ConsoleLogger::logError(const std::string& context, int errorCode) {
    std::lock_guard<std::mutex> lock(logMutex);
    std::cerr << "[" << currentTime() << "] "
              << "ERROR in " << context << ": WSA error " << errorCode << "\n";
}
