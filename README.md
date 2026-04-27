# 🛒 Smart Shopping Cart - Autonomous Follower & QR Scanner

![Project Banner](media/banner.png)

## 🌟 Overview
The **Smart Shopping Cart** is an innovative robotics project designed to revolutionize the retail experience. Built with a dual-ESP32 architecture, this intelligent vehicle follows the shopper automatically, avoids obstacles in real-time, and integrates a high-performance QR scanner to identify products and display their information on a live dashboard.

Developed by **Team OUT LAW**, this project combines embedded systems, wireless communication (ESP-NOW), and computer vision to create a hands-free, high-tech shopping assistant.

---

## 🚀 Key Features
- **🤖 Autonomous Following**: Uses IR sensors to track the user's movement and maintain a following distance.
- **🛡️ Obstacle Avoidance**: Integrated HC-SR04 ultrasonic sensor ensures the cart stops or maneuvers safely around people and objects.
- **📸 Smart QR Integration**: Utilizes an ESP32-CAM to capture live frames, decoded by a high-speed Python backend using OpenCV and PyZbar.
- **📟 Live Dashboard**: A 16x2 I2C LCD displays the current operation state, team name, and real-time product/distance data.
- **📡 Wireless Sync**: Low-latency communication between the camera (Sender) and the wheels (Receiver) via ESP-NOW protocol.
- **🎮 Remote Override**: Capable of being controlled remotely via serial or WiFi commands.

---

## 🏗️ System Architecture

The project is divided into two primary hardware modules and one software backend:

### 1. The Eye (ESP32-CAM)
*   **Role**: Visual data acquisition and wireless data transmission.
*   **Logic**: Captures images via the OV2640 sensor. It acts as a **WebServer** for the Python QR script and a **Sender** for movement data using ESP-NOW.

### 2. The Brain & Brawn (ESP32 DevKit)
*   **Role**: Motor control, sensor fusion, and local feedback.
*   **Logic**: Receives movement vectors (X, Y) and QR data from the camera. It processes Ultrasonic and IR sensor inputs to decide the final motor speeds (PWM) for the L298N driver.

### 3. The Processor (Python Backend)
*   **Role**: Computer Vision processing.
*   **Logic**: Fetches the camera stream, applies image processing to decode QR codes, and can send signals back to the ESP32 for product identification.

---

## 📊 Data Flow Diagram

```mermaid
graph TD
    subgraph "Computer Vision (Python)"
        A[qr_cam.py] -- Requests Stream --> B[ESP32-CAM]
        B -- Sends MJPEG/JPEG --> A
        A -- Decodes QR Data --> C[Console/Serial]
    end

    subgraph "Wireless Communication (ESP-NOW)"
        B -- Movement Data X,Y --> D[ESP32 Receiver]
    end

    subgraph "Hardware Control"
        D -- PWM --> E[Motor Driver L298N]
        E --> F[DC Motors]
        G[Ultrasonic HC-SR04] -- Distance --> D
        H[IR Sensors] -- Tracking --> D
        D -- Update Status --> I[I2C LCD Display]
    end
```

---

## 🔌 Hardware Components & Wiring

![Components](media/components.png)

| Component | Description | Recommended Link |
| :--- | :--- | :--- |
| **ESP32 DevKit V1** | Main controller for motors and sensors. | [Amazon](https://www.amazon.com/ESP32-Development-Board-Microcontroller-Integrated/dp/B08246MCL5) |
| **ESP32-CAM + MB** | Camera module for QR scanning. | [AliExpress](https://www.aliexpress.com/item/4000329061685.html) |
| **HC-SR04** | Ultrasonic sensor for obstacle detection. | [Amazon](https://www.amazon.com/HC-SR04-Ultrasonic-Distance-Compatible-Arduino/dp/B07XGZD61W) |
| **IR Sensor (x2)** | Infrared sensors for line/user following. | [Amazon](https://www.amazon.com/Infrared-Obstacle-Avoidance-Sensor-Module/dp/B07W97DMDV) |
| **L298N Driver** | Dual H-Bridge motor driver. | [Amazon](https://www.amazon.com/HiLetgo-Controller-Stepper-Bridge-Arduino/dp/B00M0WPa6W) |
| **LCD 16x2 I2C** | Display for status and product info. | [Amazon](https://www.amazon.com/SunFounder-Serial-Module-Display-Arduino/dp/B01GPUMP9C) |

### 🛠️ Pin Configuration

#### **ESP32 Receiver (Main Logic)**
| Pin | Component | Description |
| :--- | :--- | :--- |
| **GPIO 32/33** | LCD I2C | SDA / SCL for display |
| **GPIO 5 / 18** | Motor PWM | Speed Control (ENA / ENB) |
| **GPIO 22/23/19/21**| Motor IN | Direction Control (IN1-IN4) |
| **GPIO 25 / 26** | Ultrasonic | Trig / Echo for distance |
| **GPIO 34 / 35** | IR Sensors | Left / Right Tracking (Input Only) |

#### **ESP32-CAM (Scanner)**
| Pin | Connection | Purpose |
| :--- | :--- | :--- |
| **5V / GND** | Power Supply | 2A stable source required |
| **U0R / U0T** | USB-TTL | RX/TX for Programming |

---

## 💻 Firmware Logic

### **ESP-NOW Communication**
The project uses a custom data packet to sync state between the two ESP32s without the need for a central WiFi router:
```cpp
typedef struct {
  int x;
  int y;
  char qr[64];
} DataPacket;
```

### **Autonomous Movement**
1.  **Obstacle Check**: If distance < 25cm (Ultrasonic), the cart stops immediately.
2.  **User Tracking**:
    - Both IR sensors high -> User found, move forward.
    - Left IR blocked -> Turn right to re-align.
    - Right IR blocked -> Turn left to re-align.
3.  **Speed Control**: PWM signals (0-255) are used to provide smooth starts and stops.

---

## 🐍 Software (Python)

The Python script `qr_cam.py` handles the heavy lifting of image processing:
- **Requests Library**: Fetches the latest frame from the ESP32-CAM.
- **OpenCV**: Displays the stream and handles preprocessing.
- **PyZbar**: Performs real-time decoding of QR/Barcodes.

```python
# Quick Start for Python
pip install opencv-python pyzbar requests numpy
```

---

## 🔮 Future Roadmap
- [ ] **AI-Powered Object Tracking**: Use YOLOv8-tiny on the Python backend to follow a specific person's legs.
- [ ] **Integrated Payment System**: Allow users to pay for products directly from the cart using the QR scanner.
- [ ] **Smart Inventory**: Connect to a cloud database to sync cart contents with a mobile app.
- [ ] **Voice Assistance**: Add a speaker to announce product names and totals.

---

## 👥 Team OUT LAW
*   **Project Lead**: Kareem Atef
*   **Hardware Design**: Team OUT LAW
*   **Software Development**: Team OUT LAW

---
*Created for the College Graduation Project - 2026*
