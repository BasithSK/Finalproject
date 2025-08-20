# Factory Machine Health Monitoring Project

## Overview
This C++ project monitors the health of factory machines using sensor data. It reads machine and sensor information from a CSV file, computes health scores, and prints alerts for critical failures or missing sensors. Unit tests are provided using the Catch2 framework.

## Features
- Sensor class for temperature, pressure, and vibration readings
- Machine class to aggregate sensors and compute health
- FactoryMonitor class to manage multiple machines and analyze their status
- CSV data loading and reporting
- Unit tests for all major components

## File Structure
- `Sensor.h` / `Sensor.cpp`: Sensor class declaration and implementation
- `Machine.h` / `Machine.cpp`: Machine class declaration and implementation
- `FactoryMonitor.h` / `FactoryMonitor.cpp`: FactoryMonitor class declaration and implementation
- `main.cpp`: Loads data and prints machine status
- `test.cpp`: Unit tests using Catch2
- `catch.hpp`: Catch2 single-header test framework
- `machines.csv`: Sample machine and sensor data

## How to Build
1. **Install a C++ compiler** (e.g., g++, clang++, MSVC)
2. **Download Catch2 v2.13.10** and place `catch.hpp` in the project folder
3. **Compile the project:**
   - On Windows (PowerShell):
     ```powershell
     g++ -std=c++11 main.cpp Sensor.cpp Machine.cpp FactoryMonitor.cpp -o factory_monitor.exe
     g++ -std=c++11 test.cpp Sensor.cpp Machine.cpp FactoryMonitor.cpp -o tests.exe
     ```
   - On Linux/macOS:
     ```bash
     g++ -std=c++11 main.cpp Sensor.cpp Machine.cpp FactoryMonitor.cpp -o factory_monitor
     g++ -std=c++11 test.cpp Sensor.cpp Machine.cpp FactoryMonitor.cpp -o tests
     ```

## How to Run
- **Main program:**
  - Place your CSV file (e.g., `machines.csv`) in the project folder
  - Run:
    ```
    ./factory_monitor.exe   # or ./factory_monitor
    ```
- **Unit tests:**
  - Run:
    ```
    ./tests.exe   # or ./tests
    ```

## CSV Format
Each line: `MachineName,SensorType,Reading`
Example:
```
Machine1,Temperature,95
Machine1,Pressure,220
Machine1,Vibration,0.7
Machine2,Temperature,100
Machine2,Pressure,0
Machine2,Vibration,1.5
```

## Alerts
- **Critical Machine Failure Risk:** Health score < 50
- **Sensor Offline Warning:** Any required sensor is missing

## License
Distributed under the Boost Software License, Version 1.0.
