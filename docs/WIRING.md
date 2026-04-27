# 🔌 Wiring & Power Management Guide

This document provides a comprehensive breakdown of the hardware connections and power requirements for the Smart Shopping Cart.

## ⚡ Power System Architecture
A stable power supply is critical for the ESP32-CAM and high-torque motors.

| Power Source | Voltage | Purpose |
| :--- | :--- | :--- |
| **Li-Po Battery (2S or 3S)** | 7.4V - 11.1V | Main supply for Motor Driver (L298N) |
| **Buck Converter** | 5V Output | Regulated 5V for ESP32 and Sensors |
| **Common Ground** | 0V | **CRITICAL**: All GND pins must be connected together. |

> [!WARNING]
> The ESP32-CAM requires at least **2A of peak current** during image transmission. If your power supply is weak, the module will brownout (reset).

---

## 🚗 ESP32 Receiver (Main Logic)

The Receiver ESP32 manages the sensors and the motor driver.

### 1. Motor Driver (L298N)
| Pin on L298N | ESP32 Pin | Function |
| :--- | :--- | :--- |
| **ENA** | GPIO 5 | Speed Control (Motor A) |
| **IN1** | GPIO 22 | Direction A1 |
| **IN2** | GPIO 23 | Direction A2 |
| **ENB** | GPIO 18 | Speed Control (Motor B) |
| **IN3** | GPIO 19 | Direction B1 |
| **IN4** | GPIO 21 | Direction B2 |

### 2. Sensors & Display
| Pin on Sensor | ESP32 Pin | Function |
| :--- | :--- | :--- |
| **LCD SDA** | GPIO 32 | I2C Data |
| **LCD SCL** | GPIO 33 | I2C Clock |
| **Ultra TRIG**| GPIO 25 | Trigger Pulse |
| **Ultra ECHO**| GPIO 26 | Echo Response |
| **IR LEFT** | GPIO 34 | Left Tracking (Input) |
| **IR RIGHT**| GPIO 35 | Right Tracking (Input) |

---

## 📸 ESP32-CAM (Sender)

The Camera module handles the visual stream and sends movement vectors via ESP-NOW.

### Programming Mode
To upload code to the ESP32-CAM, you must use a USB-to-TTL adapter:

| ESP32-CAM | USB-TTL |
| :--- | :--- |
| **5V** | 5V |
| **GND** | GND |
| **U0R** | TX |
| **U0T** | RX |
| **GPIO 0** | **GND** (Only for Flashing) |

---

## 📐 Circuit Diagram (Mermaid)

```mermaid
graph LR
    subgraph "Power Supply"
        Bat[Battery 7-12V] --> Buck[Buck Converter 5V]
        Bat --> L298N_Vin[L298N 12V Pin]
    end

    subgraph "ESP32 Receiver"
        ESP_R[ESP32 DevKit]
        Buck --> ESP_R_Vin[Vin Pin]
        ESP_R --> L298N_Sig[ENA, IN1-4, ENB]
        ESP_R --> LCD[I2C LCD]
        ESP_R --> US[Ultrasonic HC-SR04]
        ESP_R --> IR[IR Sensors x2]
    end

    subgraph "ESP32 Sender"
        ESP_S[ESP32-CAM]
        Buck --> ESP_S_Vin[5V Pin]
    end

    L298N_Sig --> L298N[L298N Driver]
    L298N --> M1[Motor Left]
    L298N --> M2[Motor Right]
```
