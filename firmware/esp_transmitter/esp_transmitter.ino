#include <ESP8266WiFi.h>
#include <espnow.h>

// ⚠️ حط MAC بتاع ESP32 هنا
uint8_t carMAC[] = {0xA4, 0xF0, 0x0F, 0x5F, 0x35, 0x24};

// ================= DATA STRUCT =================
typedef struct {
  int x;   // left/right
  int y;   // forward/back
} DataPacket;

DataPacket data;

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW FAIL");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_add_peer(carMAC, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);

  Serial.println("ESP8266 Tracking Sender Ready 🎮");
}

// ================= LOOP (SIMULATED FOLLOW) =================
void loop() {

  // 🔥 هنا بدل ما تبقى manual، ممكن تربطه بموبايل بعدين
  // دلوقتي بنعمل simulate tracking

  data.x = random(-30, 30);   // يمين / شمال
  data.y = random(20, 80);    // قدام (positive = follow)

  esp_now_send(carMAC, (uint8_t*)&data, sizeof(data));

  Serial.print("X: "); Serial.print(data.x);
  Serial.print(" Y: "); Serial.println(data.y);

  delay(80); // smooth tracking stream
}
