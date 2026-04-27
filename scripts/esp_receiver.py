import serial

# 🔥 غير COM6 حسب جهازك
PORT = "COM6"
BAUD = 115200

try:
    ser = serial.Serial(PORT, BAUD)
    print("CONNECTED TO ESP32-CAM 🚀")

    while True:
        if ser.in_waiting:
            data = ser.readline().decode('utf-8').strip()
            print("FROM ESP32:", data)

except Exception as e:
    print("ERROR:", e)