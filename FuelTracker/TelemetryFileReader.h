#pragma once
#include "TelemetryRecord.h"
#include <string>
#include <fstream>

// ============================================================
//  TelemetryFileReader.h
//  Opens a telemetry CSV, reads + validates line by line.
//  Skips malformed, out-of-order, and invalid records.
// ============================================================

// Max plausible fuel for any aircraft in the data files (gallons)
constexpr float MAX_FUEL_GALLONS = 50000.0f;

class TelemetryFileReader {
public:
    explicit TelemetryFileReader(const std::string& filePath);
    ~TelemetryFileReader();

    // Returns true and fills 'record' if a valid record was read.
    // Returns false on EOF or unrecoverable error.
    bool getNextRecord(TelemetryRecord& record);

    bool isOpen() const;
    int  recordsRead()   const { return m_recordsRead; }
    int  recordsSkipped() const { return m_recordsSkipped; }

private:
    std::ifstream m_file;
    double        m_prevTimestamp   = -1.0;
    float         m_prevFuel        = -1.0f;
    int           m_recordsRead     = 0;
    int           m_recordsSkipped  = 0;
    int           m_lineNumber      = 0;
};
