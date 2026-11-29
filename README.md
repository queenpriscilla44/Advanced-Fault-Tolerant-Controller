# Advanced Fault-Tolerant Embedded Controller

A C-based fault-tolerant embedded controller designed to demonstrate sensor fault detection, system monitoring, redundancy, safe-mode operation, automatic failover, and recovery mechanisms.

The project combines **C, Embedded C, ESP32 virtual hardware, Python, and Streamlit** to explore reliability and fault tolerance in embedded systems.

---

## Project Overview

In critical embedded applications, sensor malfunctions, controller failures, and communication errors can affect overall system operation.

This project explores how an embedded controller can detect faults, respond safely, recover from failures, and maintain operation through a redundant backup controller.

The system was developed and tested through software simulation and virtual ESP32 hardware integration using Wokwi.

## Key Features

- Sensor monitoring and fault detection
- Triple Modular Redundancy (TMR) voting
- Watchdog monitoring
- Fault injection and recovery mechanisms
- Primary-to-backup controller failover
- Safe-mode operation and recovery
- Task scheduling
- UART, SPI, and I2C communication simulations
- Fault logging and CSV telemetry
- Python-based monitoring dashboard
- ESP32 virtual hardware integration using Wokwi
- Serial communication between ESP32 and the C controller using a Python bridge

## System Architecture

```text
          ESP32 Virtual Hardware
                   |
          Sensor and Button Input
                   |
             Serial Output
                   |
          Python Serial Bridge
                   |
          C Fault-Tolerant Controller
                   |
        +----------+----------+
        |                     |
   Fault Detection       Watchdog
        |                     |
        +----------+----------+
                   |
          Redundancy Management
                   |
          +--------+--------+
          |                 |
      Primary           Backup
      Controller        Controller
          |                 |
          +--------+--------+
                   |
           Fault Logger
                   |
              Telemetry
                   |
              CSV Files
                   |
          Python Dashboard
              Streamlit
```

## Hardware and Virtual Simulation

The project uses Wokwi to simulate an ESP32 DevKit V1 with:

| Component | ESP32 Pin | Purpose |
|---|---|---|
| Potentiometer | GPIO 34 | Simulated sensor input |
| LED | GPIO 2 | Fault indication |
| Pushbutton | GPIO 25 | Primary controller failure command |

### Simulation Behaviour

- Normal sensor readings are monitored within the configured operating range of 20–80%.
- Out-of-range readings trigger fault detection.
- Repeated sensor failures can cause the controller to enter safe mode.
- Valid readings allow recovery from sensor-related safe mode.
- Pressing the virtual pushbutton sends a primary controller failure command.
- The redundancy manager switches operation to the backup controller.

The ESP32 communicates with the C controller through a Python serial bridge.

## Project Demonstration

Explore the circuit, monitoring dashboard, and simulation results.

### ESP32 Circuit

![Wokwi ESP32 Circuit](media/wokwi_circuit.png.png)

### Monitoring Dashboard

![Streamlit Dashboard](media/dashboard.png.jpeg)

### Live Project Demonstration

[Watch the live project demonstration video](media/demo_video.mp4..mp4).

[View all project media](media/README.md).

*Note: Image and video links should match the actual filenames uploaded to the media folder.*

## Technologies Used

| Technology | Purpose |
|---|---|
| C / Embedded C | Controller development |
| ESP32 | Virtual hardware integration |
| Python | Serial communication bridge |
| Streamlit | Monitoring dashboard |
| Pandas | Telemetry data handling |
| Plotly | Dashboard visualisation |
| CMake | Build configuration |
| Ninja | Build system |
| Wokwi | ESP32 circuit simulation |
| UART, SPI, I2C | Communication interface simulations |

## Project Structure

```text
Advanced-Fault-Tolerant-Controller/
│
├── include/
│   ├── config.h
│   ├── controller.h
│   ├── fault_injection.h
│   ├── fault_logger.h
│   ├── redundant_controller.h
│   ├── task_scheduler.h
│   ├── telemetry.h
│   ├── uart.h
│   ├── spi.h
│   └── i2c.h
│
├── src/
│   ├── controller.c
│   ├── main.c
│   ├── watchdog.c
│   ├── fault_injection.c
│   ├── fault_logger.c
│   ├── redundant_controller.c
│   ├── task_scheduler.c
│   ├── telemetry.c
│   ├── uart.c
│   ├── spi.c
│   ├── i2c.c
│   └── live_controller.c
│
├── tests/
│   ├── test_controller.c
│   ├── test_watchdog.c
│   ├── test_scheduler.c
│   ├── test_redundant_controller.c
│   ├── test_fault_logger.c
│   ├── test_telemetry.c
│   ├── test_uart.c
│   ├── test_spi.c
│   └── test_i2c.c
│
├── hardware/
│   └── wokwi/
│       ├── diagram.json
│       ├── platformio.ini
│       ├── wokwi.toml
│       └── src/
│           └── main.cpp
│
├── media/
│   ├── README.md
│   ├── wokwi_circuit.png
│   ├── dashboard.png
│   ├── sensor_monitoring.png
│   ├── fault_detection.png
│   ├── backup_failover.png
│   └── demo_video.mp4
│
├── dashboard.py
├── esp32_c_bridge.py
├── telemetry.csv
├── fault_log.csv
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Build Instructions

### Requirements

- GCC compiler
- CMake
- Ninja
- Python 3
- Required Python packages

### Build the C Project

Run these commands from the project directory:

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

### Run Tests

```powershell
ctest --test-dir build --output-on-failure
```

The project previously completed a test run with **9 out of 9 tests passing**.

## Run the Monitoring Dashboard

Install the required packages:

```powershell
python -m pip install streamlit pandas plotly
```

Start the dashboard:

```powershell
python -m streamlit run dashboard.py
```

## ESP32 Virtual Hardware Integration

The virtual hardware firmware and circuit configuration are located in:

```text
hardware/wokwi/
```

The Python serial bridge connects the simulated ESP32 to the C controller.

Run the bridge from the project directory:

```powershell
py esp32_c_bridge.py
```

The Wokwi simulation uses an RFC2217 serial connection on port 4000.

## Validation and Testing

The following behaviours were tested:

1. Normal sensor monitoring.
2. Detection of out-of-range sensor readings.
3. Safe-mode activation after repeated sensor failures.
4. Recovery after valid sensor readings return.
5. Watchdog monitoring.
6. Primary controller failure detection.
7. Automatic switching to the backup controller.
8. UART, SPI, and I2C communication simulations.
9. Fault logging and telemetry generation.
10. Live sensor monitoring through the dashboard.

## Potential Applications

The concepts demonstrated by this project are relevant to:

- **Space Technology:** Satellite monitoring and onboard fault detection.
- **Aerospace:** Reliable control architectures and fault monitoring.
- **Industrial Automation:** Equipment monitoring and backup control.
- **Automotive Systems:** Fault detection and handling in electronic control units.

These are potential application areas. This project is an educational prototype and has not been deployed or certified for safety-critical applications.

## Project Status

- [x] Software development
- [x] Fault detection and recovery mechanisms
- [x] Controller redundancy and failover
- [x] Communication protocol simulations
- [x] Fault logging and telemetry
- [x] Python monitoring dashboard
- [x] Software testing
- [x] ESP32 virtual hardware integration using Wokwi
- [ ] Physical ESP32 hardware integration and validation

## Future Improvements

- Physical ESP32 hardware integration.
- Hardware-level fault injection and testing.
- Real sensor integration.
- Extended reliability and performance testing.
- Further improvements to controller recovery and monitoring.

## Author

**Priscilla Queen S E**

Electronics and Communication Engineering (ECE)

Interested in Embedded Systems, Fault-Tolerant Computing, and Space Technology.

---

*Developed as an educational engineering project to explore embedded system reliability, fault tolerance, redundancy, and hardware-software integration.*
