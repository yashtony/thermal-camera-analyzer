# Thermal Camera Image Analysis System

A C++ software system for real-time thermal sensor data processing, anomaly detection, and image quality enhancement — designed to mirror the engineering challenges found in ADAS thermal imaging camera systems.

## Overview

This project implements a modular, object-oriented C++ application for analyzing thermal camera output data. It covers the core software responsibilities of a thermal camera software engineer: sensor data ingestion, image quality enhancement algorithms, automated anomaly detection, dead pixel identification, and structured test validation.

## Features

### Anomaly Detection (`AnomalyDetector`)
- **Threshold scanning** — flags pixels exceeding configurable min/max temperature limits
- **Statistical outlier detection** — identifies pixels deviating beyond N standard deviations from the frame mean
- **Rapid frame-to-frame change detection** — catches sudden temperature spikes between consecutive frames
- **Dead pixel detection** — identifies pixels stuck at a constant value across a frame sequence

### Image Quality Enhancement (`ImageEnhancer`)
- **Normalization** — maps thermal values to a 0–255 display range
- **Gaussian blur** — reduces high-frequency sensor noise via kernel smoothing
- **Sobel edge detection** — highlights thermal boundaries using gradient operators
- **Histogram equalization** — improves thermal contrast for analysis
- **Temporal smoothing** — reduces noise by averaging across a frame sequence

### Data I/O (`DataIO`)
- CSV-based thermal frame ingestion (row/column grid format)
- Structured anomaly report generation with frame statistics
- Frame statistics export (min, max, mean, stddev per frame)

### Automated Test Suite (`TestRunner`)
- 14 automated tests covering all core modules
- Zero external dependencies — runs out of the box
- Validates frame statistics, detection accuracy, enhancement behavior, and edge cases

## Architecture

```
ThermalFrame       — core data structure: frame ID, timestamp, 2D temperature grid
AnomalyDetector    — detection algorithms, configurable via DetectorConfig
ImageEnhancer      — static enhancement methods (normalize, blur, edges, equalize)
DataIO             — CSV ingestion + report writing
TestRunner         — lightweight test harness (no external frameworks)
main.cpp           — automated test runner + interactive demo
```

## Build & Run

**Requirements:** C++17 compiler (g++ or MSVC), Linux or Windows

```bash
# Linux / Ubuntu
g++ -std=c++17 -O2 -o thermal_analyzer main.cpp
./thermal_analyzer

# Windows (MSVC)
cl /std:c++17 /O2 main.cpp /Fe:thermal_analyzer.exe
thermal_analyzer.exe
```

## Sample Output

```
========================================
  THERMAL ANALYZER - AUTOMATED TESTS
========================================

  [PASS] Frame stats: uniform frame mean equals set value
  [PASS] Frame stats: uniform frame stddev is zero
  [PASS] Detector: flags pixel above max threshold
  [PASS] Detector: statistical outlier flagged correctly
  [PASS] Detector: rapid change detected between frames
  [PASS] Detector: dead pixel detected across frames
  [PASS] Enhancer: gaussian blur reduces stddev
  ... (14/14 passed)

  Anomalies detected: 7
    [Row 3 Col 5] Temperature 145C exceeds max threshold 120C
    [Row 9 Col 9] Temperature -55C below min threshold -40C
    Dead pixels found: 1 — [Row 0 Col 0] stuck at 99C across 5 frames
```

## Relevance to Automotive ADAS Systems

This project was built to directly mirror the software responsibilities in thermal camera development for ADAS:

| JD Requirement | Implementation |
|---|---|
| Image quality enhancement algorithms | `ImageEnhancer` — Sobel, Gaussian, histogram EQ |
| Thermal sensor calibration software | `AnomalyDetector` with configurable thresholds |
| Automated tests for camera functions | `TestRunner` — 14 tests, zero dependencies |
| Object-oriented concepts & data structures | OOP class hierarchy, STL vectors/structs |
| Windows & Ubuntu environments | Builds on both with standard g++/MSVC |
| Technical documentation | Structured anomaly reports + CSV stats export |

## Author
Yash Shah — M.S. Computer Science, UT Arlington (May 2026)
