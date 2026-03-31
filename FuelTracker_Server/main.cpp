#include "ServerStartupManager.h"
#include "ConnectionListener.h"
#include "FuelCalculator.h"
#include "PlaneDataStore.h"
#include "ConsoleLogger.h"

// ============================================================
//  main.cpp  -  Server entry point
//
//  Usage:   Server.exe <Port>
//  Example: Server.exe 9000
// ============================================================

int main(int argc, char* argv[]) {

    // ── 1. Initialize Winsock + parse args ───────────────────
    ServerConfig config = ServerStartupManager::initialize(argc, argv);

    // ── 2. Open SQLite database ──────────────────────────────
    PlaneDataStore dataStore;
    if (!dataStore.open("telemetry.db")) {
        ConsoleLogger::log("FATAL: Could not open database. Exiting.");
        ServerStartupManager::shutdown();
        return EXIT_FAILURE;
    }

    // ── 3. Create shared FuelCalculator ─────────────────────
    FuelCalculator calculator;

    // ── 4. Start accept loop (blocks until server killed) ────
    ConnectionListener::run(config, calculator, dataStore);

    // ── 5. Cleanup ───────────────────────────────────────────
    dataStore.close();
    ServerStartupManager::shutdown();

    return EXIT_SUCCESS;
}
