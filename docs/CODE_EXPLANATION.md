# 🧠 Code Logic & Explanation

This document provides a deep dive into the firmware and software logic powering the Smart Shopping Cart.

---

## 🏎️ ESP32 Receiver Firmware (`esp_now.ino`)

The receiver is responsible for real-time decision-making.

### 1. State Management
The cart uses a simple state machine to track its movement, which is displayed on the LCD:
- `IDLE`: Waiting for commands.
- `FORWARD`: Moving ahead.
- `LEFT` / `RIGHT`: Turning.
- `STOP`: Halted due to obstacle or command.

### 2. Sensor Fusion Logic
The main loop follows a priority-based decision tree:
1.  **Safety First**: It calls `getDistance()`. If the distance is `< 25cm`, it calls `stopCar()`.
2.  **Tracking Second**: If sensors are clear, it checks the IR sensors:
    - If both are clear, it looks at the `DataPacket` received via ESP-NOW.
    - If the `x` value from the camera is `> 10`, it turns right.
    - If `x < -10`, it turns left.
    - Otherwise, it moves forward at a speed mapped from the `y` value.

### 3. PWM Speed Mapping
Instead of just ON/OFF, the cart uses `ledcWrite` to provide variable speed:
```cpp
int speed = map(y, 0, 100, 40, 120);
```
This ensures the cart doesn't "jerk" when starting and allows for proportional speed based on the camera's target proximity.

---

## 📸 ESP32-CAM Sender Firmware

The sender captures frames and transmits them. It also handles the ESP-NOW pairing logic.

### 1. WiFi Modes
The camera runs in `WIFI_AP_STA` mode. It serves as a Station to connect to a local network (for the Python script to fetch frames) and as an Access Point for the ESP-NOW peer.

### 2. ESP-NOW Callback
When the camera identifies a target (or receives a QR result from the serial port), it packs the data into a `DataPacket` and sends it to the Receiver's MAC address.

---

## 🐍 Python Processing (`qr_cam.py`)

The Python script acts as the "Heavy Processor" since the ESP32 doesn't have enough RAM for complex computer vision.

### 1. Image Fetching
It uses the `requests` library to hit the `/capture` endpoint of the ESP32-CAM:
```python
img_resp = requests.get(URL, timeout=3)
img_arr = np.array(bytearray(img_resp.content), dtype=np.uint8)
img = cv2.imdecode(img_arr, -1)
```

### 2. QR Decoding
The `pyzbar` library decodes the image. If a barcode is found, it extracts the data:
```python
for barcode in decode(img):
    qr_data = barcode.data.decode("utf-8")
    print("🔥 QR FOUND:", qr_data)
```

---

## 📡 ESP-NOW Protocol Detail

ESP-NOW is a connectionless communication protocol developed by Espressif. It allows multiple devices to talk to each other without needing a router. 
- **Latency**: Very low (< 10ms).
- **Range**: Up to 200m in open space.
- **Payload**: Maximum 250 bytes per packet (Perfect for our `DataPacket`).
