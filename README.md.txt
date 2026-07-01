# Smart LPG Monitoring and Safety System

> An ESP32-based IoT-enabled Smart LPG Monitoring and Safety System capable of real-time environmental monitoring, gas leak detection, cylinder level estimation, cloud connectivity, and GSM-based emergency alert notifications.

---

# Overview

The Smart LPG Monitoring and Safety System was developed to improve domestic LPG safety through continuous monitoring of multiple environmental and operational parameters.

The system integrates an ESP32 microcontroller with multiple sensors to monitor:

- LPG gas leakage
- Ambient temperature
- Relative humidity
- Cylinder weight
- Remaining LPG percentage

Sensor data is transmitted to a Firebase Realtime Database over Wi-Fi, enabling remote monitoring through a web dashboard or mobile application. In emergency conditions, a GSM module automatically sends SMS notifications to predefined phone numbers.

The project demonstrates the integration of embedded systems, IoT communication, cloud databases, and safety automation into a unified hardware platform.

---

# Project Objectives

- Detect LPG gas leakage
- Estimate remaining LPG cylinder level
- Monitor ambient temperature and humidity
- Send real-time data to the cloud
- Generate SMS alerts during emergencies
- Demonstrate practical IoT-based safety monitoring
- Learn sensor integration and cloud communication using ESP32

---

# System Architecture

```text
                 +------------------+
                 |    DHT11 Sensor  |
                 +--------+---------+
                          |
                          |
                 +--------v---------+
                 |                  |
                 |      ESP32       |
                 |                  |
+-----------+    |                  |    +-------------+
| MQ-2 Gas  +---->                  +----> Firebase RTDB|
| Sensor    |    |                  |    +-------------+
+-----------+    |                  |
                 |                  |
+-----------+    |                  |
| HX711 +   +---->                  |
| Load Cell |    |                  |
+-----------+    |                  |
                 |                  |
                 |                  +------> GSM Module
                 |                           |
                 |                           |
                 |                       SMS Alerts
                 |
                 +------> LEDs
                 |
                 +------> Buzzer
```

---

# Features

## Environmental Monitoring

- Ambient Temperature
- Relative Humidity

Measured using:

- DHT11 Sensor

---

## Gas Leak Detection

The MQ-2 Gas Sensor continuously monitors LPG concentration.

When the gas level exceeds a predefined threshold:

- Red alert LED activates
- Audible buzzer sounds
- Cloud database is updated
- SMS notification is transmitted

---

## LPG Cylinder Monitoring

The remaining LPG quantity is estimated using:

- HX711 Load Cell Amplifier
- Load Cell

The system calculates:

Current Cylinder Weight

↓

Gas Weight

↓

Remaining LPG Percentage

---

## IoT Cloud Connectivity

Using Wi-Fi, the ESP32 uploads sensor information to Firebase Realtime Database.

Cloud parameters include:

- Temperature
- Humidity
- Gas Level
- Gas Leak Status
- Remaining Cylinder Percentage
- Timestamp

---

## GSM Emergency Notification

When unsafe operating conditions are detected:

- Gas leakage
- High temperature
- Low cylinder level

The GSM module automatically sends SMS alerts to the registered mobile number.

---

# Hardware Components

| Component | Purpose |
|-----------|---------|
| ESP32 | Main Controller |
| MQ-2 Gas Sensor | LPG Leak Detection |
| DHT11 | Temperature & Humidity |
| HX711 | Load Cell Interface |
| Load Cell | Cylinder Weight Measurement |
| GSM Module | SMS Notifications |
| Active Buzzer | Audible Alarm |
| LEDs | Status Indication |
| Power Supply | System Power |

---

# Software Stack

## Programming

- Embedded C++
- Arduino Framework

---

## Development Environment

- Arduino IDE

---

## Cloud Services

- Firebase Realtime Database

---

## Networking

- Wi-Fi
- HTTP
- NTP Time Synchronization

---

# Repository Structure

```text
Smart-LPG-Monitoring-System/
│
├── Firmware/
│   ├── ESP32_Firebase/
│   └── ESP32_GSM/
│
├── Hardware/
│   ├── Circuit_Diagrams/
│   ├── Wiring/
│   └── Images/
│
├── Documentation/
│   ├── Report.pdf
│   ├── Architecture.pdf
│   └── Images/
│
├── Videos/
│
└── README.md
```

---

# Sensor Parameters

## Temperature

Measured using:

- DHT11

Used for:

- Overheating detection
- Environmental monitoring

---

## Humidity

Measured using:

- DHT11

Used for:

- Environmental monitoring

---

## Gas Concentration

Measured using:

- MQ-2 Sensor

Used for:

- LPG leak detection
- Hazard monitoring

---

## Cylinder Level

Measured using:

- Load Cell
- HX711

Used for:

- Remaining LPG estimation
- Cylinder replacement indication

---

# Alert Conditions

The system activates emergency alerts under the following conditions.

## Gas Leak

Condition

```
Gas Level > Threshold
```

Actions

- LED ON
- Buzzer ON
- Firebase Update
- SMS Alert

---

## High Temperature

Condition

```
Temperature > 45°C
```

Actions

- LED ON
- Buzzer ON
- Firebase Update
- SMS Alert

---

## Low Cylinder Level

Condition

```
Remaining Gas < 10%
```

Actions

- SMS Notification
- Firebase Update

---

# Firebase Data Format

Each upload contains:

```json
{
  "temperature": 31.2,
  "humidity": 58.4,
  "gas_level": 2431,
  "gas_leak": false,
  "weight_percent": 72.4,
  "timestamp": "2026-06-30 18:40:20"
}
```

---

# Skills Demonstrated

- Embedded Systems Programming
- ESP32 Development
- Sensor Interfacing
- Load Cell Calibration
- Analog Sensor Processing
- Wi-Fi Communication
- Firebase Integration
- HTTP Communication
- Cloud IoT
- GSM Communication
- Embedded Safety Systems
- Hardware Debugging
- Embedded System Integration

---

# Future Improvements

Possible future enhancements include:

- ESP32 OTA Firmware Updates
- Mobile Application
- MQTT Communication
- AI-Based Gas Consumption Prediction
- Battery Backup
- Low Power Sleep Modes
- Email Notifications
- Push Notifications
- LCD Dashboard Improvements
- PCB Design
- Enclosure Design

---

# Learning Outcomes

This project strengthened practical knowledge in:

- Embedded System Design
- IoT Architecture
- Cloud Connectivity
- Wireless Communication
- Embedded Networking
- Sensor Calibration
- Real-Time Monitoring
- Safety-Critical System Development

---

# Repository Status

**Completed**

Future updates may include PCB implementation, enclosure optimization, mobile applications, and predictive analytics for LPG consumption.

---

# Author

**Anusheel Singh**

Electronics and Communication Engineering

Areas of Interest

- Embedded Systems
- Internet of Things (IoT)
- Hardware Design
- Control Systems
- Robotics
- Cloud-Connected Embedded Systems

---

This repository demonstrates the integration of embedded hardware, cloud connectivity, and wireless communication to build a practical IoT-based LPG safety monitoring solution.