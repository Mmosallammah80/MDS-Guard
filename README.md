# MDS Guard — Malware Detection System

<p align="center">
  <img src="docs/screenshots/01-dashboard.png" alt="MDS Guard dashboard" width="820">
</p>

<p align="center">
  <b>C++17 · Qt 6 Widgets · CMake · Windows 10/11 (64-bit)</b><br>
  A read-only malware scanner with real OS monitoring and clearly-labelled OS simulations.
</p>

---

## Overview

**MDS Guard** is a Windows desktop security application that inspects files and
reports malware indicators **without ever executing them**. It was built as a
final project for the *Object-Oriented Programming* and *Operating Systems*
courses, and it demonstrates both subjects in a single working product:

- a complete **malware-detection pipeline** (hashing, signatures, heuristics,
  file-type validation and metadata analysis);
- **real operating-system data** (CPU, memory, processes, file metadata, free
  space) read through the Win32 API;
- **educational OS simulations** (process states, CPU scheduling and memory
  allocation) that are always clearly labelled, so they are never confused with
  real behaviour;
- a clean **Qt 6 interface** with eight pages, including a standalone
  **File Manager** tab.

> **Safety:** files are only opened for reading, hashed and analysed. Nothing is
> executed. The built-in *Generate Safe Test Samples* tool creates harmless files
> that trigger every detection technique, so the project can be demoed without
> any real malware.

---

## Features

### Detection Core
- **SHA-256 hash matching** against a trusted local signature database.
- **Byte-signature search** using Boyer–Moore–Horspool.
- **Heuristic scoring** for suspicious API names, packed high-entropy
  executables and hidden executables, with an adjustable threshold.
- **File-type validation** from magic bytes — catches disguised executables and
  double extensions such as `invoice.pdf.exe`.
- **Metadata analysis** for hidden executables, `.scr`/`.pif` programs and
  executables running from `Temp`.
- Quick / Full / Custom scans with live progress, cancellation and a detailed
  activity log.
- Persistent scan history with **HTML / CSV / TXT** report export.

### Operating System Module
| Feature | Type | Source |
|---|---|---|
| CPU usage, memory usage | **Real** | `GetSystemTimes`, `GlobalMemoryStatusEx` |
| Process list (PID, threads, working set, parent) | **Real** | `CreateToolhelp32Snapshot`, `GetProcessMemoryInfo` |
| File size / dates / attributes / permissions | **Real** | `std::filesystem`, `GetFileAttributesW` |
| PCB and five-state process model | Simulated | `ProcessManager` with validated transitions |
| CPU scheduling + Gantt chart | Simulated | FCFS, SJF, SRTF, Round Robin, Priority (preemptive & non-preemptive) |
| Memory allocation | Simulated | First / Best / Worst Fit with coalescing and fragmentation stats |

### GUI
Eight pages share one modern white theme:

1. **Dashboard** — security overview and recent activity
2. **Scan Center** — quick, full and custom scans
3. **Threat Center** — detections grouped by severity, with explanations
4. **System Monitor** — real data, process simulation, memory simulation
5. **File Manager** — standalone real-file browser (OS-validated)
6. **CPU Scheduling** — algorithm comparison and Gantt chart
7. **Scan History** — previous scans and report export
8. **Settings** — thresholds, exclusions and safe sample generation

### Object-Oriented Programming concepts
Encapsulation · inheritance (`ThreatDetector`, `CPUScheduler` hierarchies) ·
polymorphism (virtual `analyze()` / `schedule()`) · abstraction (`ISystemMonitor`
and other interfaces) · composition (`DetectionEngine` owns its detectors) ·
enums and structs · RAII and smart pointers.

---

## Screenshots

| | |
|---|---|
| ![Dashboard](docs/screenshots/01-dashboard.png) | ![Scan Center](docs/screenshots/02-scan-center.png) |
| **Dashboard** | **Scan Center** |
| ![Threat Center](docs/screenshots/03-threat-center.png) | ![File Manager](docs/screenshots/05-file-manager.png) |
| **Threat Center** | **File Manager** |
| ![System Monitor](docs/screenshots/04-system-monitor.png) | ![CPU Scheduling](docs/screenshots/06-cpu-scheduling.png) |
| **System Monitor** | **CPU Scheduling** |

---

## Build & run

### Option A — run the ready build (no installation)
A ready-to-run Windows build accompanies the LMS submission. Extract it and run
`MalwareDetectionSystem.exe`. **Windows 10/11 64-bit** is the only requirement —
no Qt, Visual Studio, CMake or internet connection is needed. If SmartScreen
appears, choose *More info → Run anyway*.

### Option B — build from source
Requirements: **Qt 6.4+** (MSVC 2019/2022 64-bit kit), **CMake ≥ 3.21**, Ninja or
MinGW.

```bat
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release ^
      -DCMAKE_PREFIX_PATH=C:/Qt/6.7.2/msvc2019_64
cmake --build build
build\MalwareDetectionSystem.exe
```

Or open `CMakeLists.txt` in Qt Creator, select a Qt 6 kit, then **Build** and
**Run**. On Windows the build copies the Qt DLLs next to the executable
automatically (`windeployqt`).

---

## Project structure

```
MDS-Guard/
├── main.cpp                 complete C++17 + Qt 6 application
├── CMakeLists.txt           build configuration
├── CMakePresets.json        ready-made build presets
├── README.md
├── LICENSE
└── docs/
    ├── Submission_Report.pdf        short submission report (this project)
    └── screenshots/                 application screenshots
```

The design is modular in concept — **Common** models and utilities, **Core**
detection, **Operating System** monitoring/scheduling/memory, and the **GUI**
connected through an `AppController` — implemented in a single translation unit
so the project builds and ships as one easily portable executable.

---

## Demo in 3 minutes

1. Open the app and show the **Dashboard**.
2. **Settings → Generate Safe Test Samples** into an empty folder.
3. **Scan Center → Custom Scan → Add Folder** and start the scan.
4. **Threat Center**: open a detection and explain the reason and severity.
5. **File Manager**: browse a real folder; show OS-validated size, dates and
   permissions.
6. **System Monitor** and **CPU Scheduling**: show real data, then run a
   scheduling simulation with the Gantt chart.
7. **Scan History → Export Report** (HTML).

Expected sample results: hash match (Critical), signature (High), heuristic
score 85 (High), disguised `.pdf` (High), double extension (Medium), fake `.exe`
(Low), `.scr` (Medium), clean file (no detection).

---

## Team

| # | Student Name | ID |
|---|---|---|
| 1 | Mahmoud Nasef Abdelmonem | 192400432 |
| 2 | Zeyad Mohamed Elnagar | 192400680 |
| 3 | Bishoy Rafat | 192400390 |
| 4 | Malak Ahmed | 192400731 |
| 5 | Jana Ahmed | 1920400772 |
| 6 | Rawan Ahmed | 192400664 |

---

## Report

- **Submission report:** [`docs/Submission_Report.pdf`](docs/Submission_Report.pdf)

---

## License

Released under the MIT License — see [`LICENSE`](LICENSE).
