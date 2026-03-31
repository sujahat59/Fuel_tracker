#include "TelemetryFileReader.h"
#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>

// ============================================================
//  TelemetryFileReader.cpp
// ============================================================

TelemetryFileReader::TelemetryFileReader(const std::string& filePath) {
    m_file.open(filePath);
    if (!m_file.is_open()) {
        std::cerr << "[TelemetryFileReader] ERROR: Cannot open file '" << filePath << "'\n";
        std::exit(EXIT_FAILURE);
    }
    std::cout << "[TelemetryFileReader] Opened: " << filePath << "\n";
}

TelemetryFileReader::~TelemetryFileReader() {
    if (m_file.is_open()) m_file.close();
}

bool TelemetryFileReader::isOpen() const {
    return m_file.is_open();
}

bool TelemetryFileReader::getNextRecord(TelemetryRecord& record) {
    std::string line;

    while (std::getline(m_file, line)) {
        m_lineNumber++;

        // Skip empty lines and comment/header lines
        if (line.empty() || line[0] == '#' || line[0] == '\r') continue;

        // ── Parse CSV fields ─────────────────────────────────
        std::stringstream ss(line);
        std::string       field0, field1;

        if (!std::getline(ss, field0, ',') || !std::getline(ss, field1, ',')) {
            std::cerr << "[TelemetryFileReader] WARNING: Skipping malformed line "
                      << m_lineNumber << ": '" << line << "'\n";
            m_recordsSkipped++;
            continue;
        }

        double parsedTimestamp   = 0.0;
        float  parsedFuel        = 0.0f;

        try {
            parsedTimestamp = std::stod(field0);
            parsedFuel      = std::stof(field1);
        } catch (...) {
            std::cerr << "[TelemetryFileReader] WARNING: Skipping malformed line "
                      << m_lineNumber << ": '" << line << "'\n";
            m_recordsSkipped++;
            continue;
        }

        // ── Validation 1: timestamp must be strictly increasing ──
        if (m_prevTimestamp >= 0.0 && parsedTimestamp <= m_prevTimestamp) {
            std::cerr << "[TelemetryFileReader] WARNING: Skipping out-of-order timestamp "
                      << parsedTimestamp << " at line " << m_lineNumber << "\n";
            m_recordsSkipped++;
            continue;
        }

        // ── Validation 2: fuel must be in valid range ─────────
        if (parsedFuel < 0.0f || parsedFuel > MAX_FUEL_GALLONS) {
            std::cerr << "[TelemetryFileReader] WARNING: Skipping invalid fuel value "
                      << parsedFuel << " at line " << m_lineNumber << "\n";
            m_recordsSkipped++;
            continue;
        }

        // ── Validation 3: fuel should not increase mid-flight ─
        if (m_prevFuel >= 0.0f && parsedFuel > m_prevFuel) {
            std::cerr << "[TelemetryFileReader] WARNING: Unexpected fuel increase at timestamp "
                      << parsedTimestamp << " (line " << m_lineNumber << ") — skipping\n";
            m_recordsSkipped++;
            continue;
        }

        // ── All validations passed ────────────────────────────
        m_prevTimestamp = parsedTimestamp;
        m_prevFuel      = parsedFuel;
        m_recordsRead++;

        record.timestamp     = parsedTimestamp;
        record.fuelRemaining = parsedFuel;
        return true;
    }

    // EOF reached
    std::cout << "[TelemetryFileReader] EOF reached. Records read: " << m_recordsRead
              << "  Skipped: " << m_recordsSkipped << "\n";
    return false;
}
