#include "PlaneDataStore.h"
#include "ConsoleLogger.h"
#include <ctime>
#include <sstream>
#include <iomanip>

// ============================================================
//  PlaneDataStore.cpp
// ============================================================

PlaneDataStore::PlaneDataStore() : m_db(nullptr) {}

PlaneDataStore::~PlaneDataStore() {
    close();
}

bool PlaneDataStore::open(const std::string& dbPath) {
    std::lock_guard<std::mutex> lock(m_mutex);

    int rc = sqlite3_open(dbPath.c_str(), &m_db);
    if (rc != SQLITE_OK) {
        ConsoleLogger::log("ERROR: Cannot open database: " +
                           std::string(sqlite3_errmsg(m_db)));
        m_db = nullptr;
        return false;
    }

    createTableIfNotExists();
    ConsoleLogger::log("Database opened: " + dbPath);
    return true;
}

void PlaneDataStore::createTableIfNotExists() {
    // Called while mutex is already held
    const char* sql =
        "CREATE TABLE IF NOT EXISTS flights ("
        "  id          INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  planeID     INTEGER NOT NULL,"
        "  avgFuel     REAL    NOT NULL,"
        "  packetCount INTEGER NOT NULL,"
        "  flightTime  TEXT    NOT NULL"
        ");";

    char* errMsg = nullptr;
    int rc = sqlite3_exec(m_db, sql, nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        ConsoleLogger::log("ERROR: Failed to create table: " + std::string(errMsg));
        sqlite3_free(errMsg);
    }
}

void PlaneDataStore::storeFlight(uint32_t planeID, double avgFuelConsumption, int packetCount) {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (!m_db) return;

    // Get current timestamp as string
    std::time_t now = std::time(nullptr);
    std::tm     tm{};
    localtime_s(&tm, &now);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    std::string timeStr = oss.str();

    const char* sql =
        "INSERT INTO flights (planeID, avgFuel, packetCount, flightTime) "
        "VALUES (?, ?, ?, ?);";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        ConsoleLogger::log("ERROR: Failed to prepare INSERT statement.");
        return;
    }

    sqlite3_bind_int(stmt,    1, static_cast<int>(planeID));
    sqlite3_bind_double(stmt, 2, avgFuelConsumption);
    sqlite3_bind_int(stmt,    3, packetCount);
    sqlite3_bind_text(stmt,   4, timeStr.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        ConsoleLogger::log("ERROR: Failed to insert flight record.");
    }

    sqlite3_finalize(stmt);
}

double PlaneDataStore::getLifetimeAvg(uint32_t planeID) {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (!m_db) return 0.0;

    const char* sql =
        "SELECT AVG(avgFuel) FROM flights WHERE planeID = ?;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return 0.0;
    }

    sqlite3_bind_int(stmt, 1, static_cast<int>(planeID));

    double result = 0.0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        result = sqlite3_column_double(stmt, 0);
    }

    sqlite3_finalize(stmt);
    return result;
}

void PlaneDataStore::close() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_db) {
        sqlite3_close(m_db);
        m_db = nullptr;
    }
}
