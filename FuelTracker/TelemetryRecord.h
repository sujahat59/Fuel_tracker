#pragma once

// ============================================================
//  TelemetryRecord.h  -  Single parsed + validated CSV record
// ============================================================

struct TelemetryRecord {
    double timestamp;       // Seconds since flight start
    float  fuelRemaining;   // Gallons remaining
};
