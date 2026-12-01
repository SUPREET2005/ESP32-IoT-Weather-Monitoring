# IoT Weather Monitoring with Verilog-Based Alert Control

## Project Overview

This project presents an IoT-based weather and environmental monitoring system using ESP32, multiple sensors, and Verilog-based digital alert control.

The system collects environmental parameters such as temperature, humidity, air quality, and rainfall. ESP32 processes sensor readings and communicates the collected data to a server over Wi-Fi. A Verilog-based alert resolver is designed to identify warning and critical conditions based on sensor inputs.

## Key Features

- Real-time temperature and humidity monitoring using DHT11.
- Air quality monitoring using MQ-135.
- Rain detection using a rain sensor.
- Wireless data transmission using ESP32 and Wi-Fi.
- Verilog-based sensor alert classification and priority resolution.
- Functional simulation of the Verilog module using a testbench.

## Hardware Components

- ESP32 Development Board
- DHT11 Temperature and Humidity Sensor
- MQ-135 Gas Sensor
- Rain Sensor Module
- Connecting Wires and Breadboard

## Technologies Used

| Category | Technologies |
|---|---|
| Microcontroller | ESP32 |
| Programming | C++ / Arduino |
| Hardware Description Language | Verilog HDL |
| Sensors | DHT11, MQ-135, Rain Sensor |
| Communication | Wi-Fi, HTTP |
| Simulation | Icarus Verilog, GTKWave |

## System Architecture

1. Sensors collect environmental data.
2. ESP32 reads and processes sensor values.
3. Sensor readings are transmitted to a server through Wi-Fi.
4. Sensor conditions are converted into digital status inputs.
5. The Verilog alert resolver evaluates the sensor conditions.
6. The system identifies the highest-priority alert condition.

## Verilog Implementation

The Verilog module processes four sensor status inputs:

- Humidity
- Rainfall
- Air Quality
- Temperature

It generates three outputs:

- Active Sensor ID
- Highest Severity
- Alert Trigger

The design supports NORMAL, WARNING, and CRITICAL status levels, with priority-based alert selection.

## Repository Structure

- `firmware/` – ESP32 firmware source code.
- `verilog/` – Verilog module, testbench and simulation files.
- `documentation/` – Research paper, project report and presentation.
- `images/` – Project photographs and diagrams.

## Future Scope

- PCB development for hardware integration.
- Improved sensor calibration and measurement accuracy.
- Integration with FPGA hardware for Verilog-based alert processing.
- Enhanced monitoring dashboard and data visualisation.
- Further optimisation of the alert control system.

## Project Documentation

Research paper, minor project report, and presentation are available in the `documentation/` folder.

---

**Project Domain:** Embedded Systems | IoT | Digital Hardware Design

**Academic Project – Electronics and Communication Engineering**
