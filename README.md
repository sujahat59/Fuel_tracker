# FuelTracker — Aircraft Telemetry Client/Server System
### CSCN73060 — Group Project 2 | Conestoga College

> A distributed client/server application that monitors real-time aircraft fuel consumption using live telemetry data transmitted over TCP/IP.

---

## Team Members
- Mohammed Sujahat Ali
- Tao Boyce
- Alexa Bowman

---

## Project Overview

While an aircraft is in flight, the onboard system (**Client**) streams live telemetry data over a TCP/IP connection to the ground-based station (**Server**). The server tracks fuel consumption in real-time, calculates running averages per aircraft, and persists flight records to a SQLite database.

---

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                        SERVER                               │
│                                                             │
│  ConnectionListener  ──►  WorkerThread (one per client)     │
│         │                      │                           │
│         │               PacketParser                        │
│         │                      │                           │
│         │               FuelCalculator                      │
│         │                      │                           │
│         │               PlaneDataStore (SQLite)             │
│         │                      │                           │
│         └──────────────  ConsoleLogger                      │
└─────────────────────────────────────────────────────────────┘
              ▲ TCP/IP (16-byte binary packets)
              │
┌─────────────────────────────────────────────────────────────┐
│                        CLIENT                               │
│                                                             │
│  ClientStartupManager                                       │
│         │                                                   │
│  ConnectionManager  ──► Receives Plane ID from server       │
│         │                                                   │
│  TelemetryFileReader  ──► Reads + validates CSV data        │
│         │                                                   │
│  PacketBuilder  ──► Serializes to 16-byte binary            │
│         │                                                   │
│  TransmissionController  ──► Producer-consumer send loop    │
└─────────────────────────────────────────────────────────────┘
```

### Packet Format (16 bytes, network byte order)
| Bytes | Field | Type |
|-------|-------|------|
| 0–3 | PlaneID | uint32_t |
| 4–11 | Timestamp | double |
| 12–15 | FuelRemaining | float |

---

## Prerequisites

- Windows 10/11 (64-bit)
- Visual Studio 2022 with **Desktop development with C++** workload
- SQLite amalgamation files (`sqlite3.h`, `sqlite3.c`, `sqlite3ext.h`) — see Setup below

---

## Project Structure

```
FuelTracker/
├── FuelTracker/                  ← Client project
│   ├── ClientConfig.h
│   ├── ClientStartupManager.h/cpp
│   ├── ConnectionManager.h/cpp
│   ├── TelemetryFileReader.h/cpp
│   ├── PacketBuilder.h/cpp
│   ├── TransmissionController.h/cpp
│   ├── Protocol.h                ← Shared packet definition
│   ├── TelemetryRecord.h
│   └── main.cpp
│
├── FuelTracker_Server/           ← Server project
│   ├── ServerConfig.h
│   ├── ServerStartupManager.h/cpp
│   ├── ConnectionListener.h/cpp
│   ├── WorkerThread.h/cpp
│   ├── PacketParser.h/cpp
│   ├── FuelCalculator.h/cpp
│   ├── PlaneDataStore.h/cpp
│   ├── ConsoleLogger.h/cpp
│   ├── sqlite3.h                 ← SQLite amalgamation (add manually)
│   ├── sqlite3.c                 ← SQLite amalgamation (add manually)
│   ├── sqlite3ext.h              ← SQLite amalgamation (add manually)
│   └── main.cpp
│
├── data/                         ← Telemetry data files
│   ├── katl-kefd-B737-700.txt
│   ├── Telem_2023_3_12 14_56_40.txt
│   ├── Telem_2023_3_12 16_26_4.txt
│   └── Telem_czba-cykf-pa28-w2_2023_3_1 12_31_27.txt
│
├── FuelTracker.sln               ← Visual Studio solution
└── README.md
```

---

## Setup Instructions

### Step 1 — Clone the repository
```
git clone https://github.com/sujahat59/Fuel_tracker.git
cd Fuel_tracker
```

### Step 2 — Get SQLite amalgamation files
1. Go to https://www.sqlite.org/download.html
2. Download **sqlite-amalgamation-XXXXXXX.zip**
3. Extract and copy these 3 files into `FuelTracker_Server/`:
   - `sqlite3.h`
   - `sqlite3.c`
   - `sqlite3ext.h`

### Step 3 — Open in Visual Studio
1. Open `FuelTracker.sln`
2. You will see two projects: **FuelTracker** (client) and **FuelTracker_Server** (server)

### Step 4 — Configure include paths

**For FuelTracker (Client):**
Right click `FuelTracker` → Properties → C/C++ → General → Additional Include Directories:
```
$(ProjectDir)
```

**For FuelTracker_Server:**
Right click `FuelTracker_Server` → Properties → C/C++ → General → Additional Include Directories:
```
$(ProjectDir)
$(SolutionDir)FuelTracker
```
Then → Linker → Input → Additional Dependencies → add:
```
Ws2_32.lib
```

### Step 5 — Build
Press `Ctrl+Shift+B` to build the entire solution. Both projects should compile with 0 errors.

---

## Running the Application

> **Always start the Server before the Client.**

### Start the Server
Open a terminal in `x64\Debug\` and run:
```
.\FuelTracker_Server.exe <Port>
```
Example:
```
.\FuelTracker_Server.exe 9000
```
You should see:
```
========================================
  Aircraft Telemetry Server
  CSCN73060 - Group Project 2
========================================

[HH:MM:SS] Server starting on port 9000...
[HH:MM:SS] Database opened: telemetry.db
[HH:MM:SS] Server listening on port 9000. Waiting for connections...
```

### Start the Client
Open a **second terminal** in `x64\Debug\` and run:
```
.\FuelTracker.exe <ServerIP> <Port> <TelemetryFile>
```
Example (same PC):
```
.\FuelTracker.exe 127.0.0.1 9000 katl-kefd-B737-700.txt
```
Example (different PC on LAN):
```
.\FuelTracker.exe 192.168.1.10 9000 katl-kefd-B737-700.txt
```

> Make sure the telemetry `.txt` file is in the same folder as the `.exe`

### Expected Output

**Client:**
```
[ClientStartupManager] Winsock initialized.
[ClientStartupManager] Target server: 127.0.0.1:9000
[ConnectionManager] Connected to 127.0.0.1:9000  |  Assigned Plane ID: 1
[TelemetryFileReader] Opened: katl-kefd-B737-700.txt
[TelemetryFileReader] EOF reached. Records read: 8523  Skipped: 42
[TransmissionController] Transmission complete. 8523 packets sent.
[ConnectionManager] Disconnected from server.
[Main] Flight complete for Plane ID 1. Total packets sent: 8523
```

**Server:**
```
[HH:MM:SS] New connection from 127.0.0.1 — assigning Plane ID 1
[HH:MM:SS] Plane 1 connected from 127.0.0.1
[HH:MM:SS] Plane 1  |  Packets: 100  |  Current avg: 228.15 gal/hr
...
[HH:MM:SS] Plane 1 disconnected. Flight avg: 648.35 gal/hr  |  Lifetime avg: 648.35 gal/hr
```

---

## Load Testing (Multiple Clients)

To run multiple clients simultaneously, use the provided batch script.

1. Copy `LoadTest_Batch.bat` to `x64\Debug\`
2. Edit the `count` variable to set how many clients to spawn
3. Run:
```
.\LoadTest_Batch.bat
```

The server handles unlimited concurrent connections using a thread-per-connection model.

---

## Database

Flight records are stored in `telemetry.db` (SQLite) in the same directory as the server executable.

Schema:
```sql
CREATE TABLE flights (
    id          INTEGER PRIMARY KEY AUTOINCREMENT,
    planeID     INTEGER NOT NULL,
    avgFuel     REAL    NOT NULL,
    packetCount INTEGER NOT NULL,
    flightTime  TEXT    NOT NULL
);
```

To inspect the database, use [DB Browser for SQLite](https://sqlitebrowser.org/).

---

## Available Telemetry Data Files

| File | Aircraft | Route |
|------|----------|-------|
| `katl-kefd-B737-700.txt` | Boeing 737-700 | Atlanta → Houston |
| `Telem_2023_3_12 14_56_40.txt` | — | Flight 1 |
| `Telem_2023_3_12 16_26_4.txt` | — | Flight 2 |
| `Telem_czba-cykf-pa28-w2_2023_3_1 12_31_27.txt` | Piper PA-28 | CZBA → CYKF |

---

## Notes

- SQLite files (`sqlite3.h`, `sqlite3.c`, `sqlite3ext.h`) are **not included** in the repo due to size. Download from sqlite.org as described in Setup Step 2.
- The `telemetry.db` database file is generated automatically on first server run.
- For multi-PC testing, replace `127.0.0.1` with the server machine's LAN IP address.
