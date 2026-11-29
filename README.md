# Advanced Fault-Tolerant Embedded Controller

## Project Overview

An embedded fault-tolerant controller developed using C11, ESP32 virtual hardware, and Python. The system demonstrates sensor monitoring, fault detection, safe-mode recovery, watchdog monitoring, redundant controller failover, communication simulations, and real-time telemetry visualization.

The project explores reliability and fault-handling techniques used in embedded and safety-oriented systems.

## Objectives

- Monitor sensor readings and detect abnormal values.
- Implement fault detection and recovery mechanisms.
- Demonstrate Triple Modular Redundancy (TMR) voting.
- Monitor controller operation using a watchdog.
- Simulate hardware and controller failures.
- Implement primary and backup controller failover.
- Simulate UART, SPI, and I2C communication.
- Record system telemetry and fault events.
- Visualize system behaviour through a Python dashboard.
- Integrate virtual ESP32 hardware with the C controller.

## Features

### 1. Sensor Monitoring
Reads sensor values and checks them against configured operating limits.

### 2. Fault Detection and Safe Mode
Detects abnormal sensor readings and transitions the controller into a safe state after repeated faults.

### 3. Recovery Mechanism
Supports recovery when valid sensor readings return.

### 4. Triple Modular Redundancy
Implements voting logic to demonstrate redundant data validation.

### 5. Watchdog Monitoring
Monitors controller execution using watchdog functionality.

### 6. Fault Injection
Simulates sensor and controller failures to validate fault-handling behaviour.

### 7. Redundant Controller
Implements primary and backup controller logic with automatic failover when primary failure is detected.

### 8. Communication Simulation
Includes UART, SPI, and I2C communication simulations and communication-error handling.

### 9. Fault Logging and Telemetry
Records controller states, sensor readings, watchdog status, communication status, and fault events in CSV files.

### 10. Monitoring Dashboard
A Python Streamlit dashboard visualizes sensor readings, controller status, and fault history.

### 11. Virtual Hardware Integration
Uses an ESP32 virtual circuit in Wokwi with:
- Potentiometer for sensor input
- LED for fault indication
- Pushbutton for primary-controller failure injection
- Serial communication with the C controller

A Python serial bridge connects the Wokwi ESP32 output to the C controller.

## System Architecture

```text
        WOKWI ESP32 VIRTUAL HARDWARE
                    |
          Potentiometer / Button
                    |
             Serial Output
                    |
          Python Serial Bridge
                    |
             C Controller
                    |
       +------------+-------------+
       |            |             |
  Sensor Fault   Watchdog     Fault Injection
  Detection      Monitoring
       |            |             |
       +------------+-------------+
                    |
          Redundant Controller
             PRIMARY / BACKUP
                    |
          Telemetry and Logger
                    |
                CSV Files
                    |
          Python Streamlit
                Dashboard
```

## Technologies Used

| Technology | Purpose |
|---|---|
| C11 / Embedded C | Controller logic |
| ESP32 | Virtual hardware platform |
| Wokwi | Hardware simulation |
| Python | Serial bridge and dashboard |
| Streamlit | Monitoring dashboard |
| Pandas | Telemetry data processing |
| Plotly | Dashboard visualization |
| CMake | Build configuration |
| GCC | C compiler |
| UART, SPI, I2C | Communication simulations |

## Project Structure

```text
Advanced-Fault-Tolerant-Controller/
|
|-- include/
|   |-- controller.h
|   |-- config.h
|   |-- telemetry.h
|   |-- fault_logger.h
|   |-- redundant_controller.h
|
|-- src/
|   |-- controller.c
|   |-- live_controller.c
|   |-- fault_injection.c
|   |-- redundant_controller.c
|   |-- fault_logger.c
|   |-- telemetry.c
|   |-- watchdog.c
|   |-- controller_scheduler_demo.c
|
|-- tests/
|-- dashboard.py
|-- esp32_c_bridge.py
|-- CMakeLists.txt
|-- .gitignore
|-- README.md
```

Additional test and communication source files are maintained in the project.

## Build and Run

### Requirements

- GCC
- CMake
- Python 3
- Wokwi simulator for virtual hardware integration

### Build the C project

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

### Run software tests

```powershell
ctest --test-dir build --output-on-failure
```

### Run the Python dashboard

```powershell
python -m pip install streamlit pandas plotly
python -m streamlit run dashboard.py
```

### Virtual ESP32 Integration

The Wokwi ESP32 simulator provides sensor readings and failure commands through a serial interface. The Python bridge forwards these inputs to the live C controller.

The Wokwi firmware and circuit configuration are maintained as part of the virtual hardware integration work.

## Validation and Demonstration

The following behaviours were demonstrated:

- Normal sensor readings received by the C controller.
- Detection of sensor readings outside the configured operating range.
- Transition into safe mode after repeated sensor faults.
- Recovery after valid sensor readings return.
- Primary controller failure triggered through a virtual pushbutton.
- Automatic switch to the backup controller.
- Telemetry and fault-log CSV updates.
- Dashboard display of controller state, active controller, sensor values, and fault history.

The software test suite previously reported 9/9 tests passing.

## Project Status

- Software development: Completed
- Software testing: Completed
- Virtual hardware integration: Completed
- Physical ESP32 integration: Planned

## Future Improvements

- Validate the system using a physical ESP32 development board.
- Connect real sensors and external fault indicators.
- Perform hardware-level communication testing.
- Expand fault injection and recovery scenarios.
- Improve real-time monitoring and diagnostics.

## Author

Priscilla Queen S E

Electronics and Communication Engineering  
Interests: Embedded Systems, Fault-Tolerant Systems, and Space Technology

---

This project is an educational embedded systems prototype. It has not been certified or qualified for safety-critical or flight applications.
