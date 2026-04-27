import cv2
import numpy as np
import requests
from pyzbar.pyzbar import decode

URL = "http://10.135.29.183/capture"

print("🚀 QR SCANNER STARTED")

while True:
    try:
        img_resp = requests.get(URL, timeout=3)
        img_arr = np.array(bytearray(img_resp.content), dtype=np.uint8)
        img = cv2.imdecode(img_arr, -1)

        for barcode in decode(img):
            qr_data = barcode.data.decode("utf-8")
            print("🔥 QR FOUND:", qr_data)

        cv2.imshow("ESP32-CAM", img)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    except Exception as e:
        print("ERROR:", e)