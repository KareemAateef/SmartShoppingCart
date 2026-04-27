#include <WiFi.h>
#include <esp_now.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ================= I2C LCD =================
#define SDA_PIN 32
#define SCL_PIN 33

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ================= TEAM NAME =================
const char* teamName = "OUT LAW";

// ================= MOTORS =================
#define ENA 5
#define ENB 18
#define IN1 22
#define IN2 23
#define IN3 19
#define IN4 21

// ================= ULTRASONIC =================
#define TRIG 25
#define ECHO 26

// ================= IR =================
#define IR_LEFT 34
#define IR_RIGHT 35

// ================= DATA =================
typedef struct {
  int x;
  int y;
  char qr[64];
} DataPacket;

DataPacket data;

char lastQR[64] = "";
String carState = "IDLE";
long lastDist = 0;

// ================= MOTOR =================
void forward(int sp) {
  carState = "FORWARD";

  ledcWrite(0, sp);
  ledcWrite(1, sp);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void left(int spL, int spR) {
  carState = "LEFT";

  ledcWrite(0, spL);
  ledcWrite(1, spR);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right(int spL, int spR) {
  carState = "RIGHT";

  ledcWrite(0, spL);
  ledcWrite(1, spR);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {
  carState = "STOP";

  ledcWrite(0, 0);
  ledcWrite(1, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ================= ULTRASONIC =================
long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);
  lastDist = duration * 0.034 / 2;

  return lastDist;
}

// ================= IR =================
bool leftBlocked() { return digitalRead(IR_LEFT) == LOW; }
bool rightBlocked() { return digitalRead(IR_RIGHT) == LOW; }

// ================= ESP-NOW =================
void onReceive(const uint8_t *mac, const uint8_t *incomingData, int len) {
  memcpy(&data, incomingData, sizeof(data));

  if (strlen(data.qr) > 0) {
    if (strcmp(lastQR, data.qr) != 0) {
      strcpy(lastQR, data.qr);
    }
  }
}

// ================= SETUP =================
void setup() {

  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("TEAM: OUT LAW");
  delay(1500);
  lcd.clear();

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);

  stopCar();

  ledcSetup(0, 1000, 8);
  ledcSetup(1, 1000, 8);
  ledcAttachPin(ENA, 0);
  ledcAttachPin(ENB, 1);

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);

  Serial.println("CAR READY 🚗 OUT LAW");
}

// ================= LOOP =================
void loop() {

  long dist = getDistance();

  if (dist > 0 && dist < 25) {
    stopCar();
  }
  else if (leftBlocked() && rightBlocked()) {
    stopCar();
  }
  else if (leftBlocked()) {
    right(50, 80);
  }
  else if (rightBlocked()) {
    left(80, 50);
  }
  else {
    int x = data.x;
    int y = data.y;

    int speed = map(y, 0, 100, 40, 120);

    if (abs(x) < 10) {
      forward(speed);
    }
    else if (x > 10) {
      right(speed, speed - 30);
    }
    else if (x < -10) {
      left(speed - 30, speed);
    }
  }

  // ================= LCD DASHBOARD =================
  lcd.setCursor(0,0);
  lcd.print("OUT LAW ");
  lcd.print(carState);
  lcd.print("   ");

  lcd.setCursor(0,1);

  if (strlen(lastQR) > 0) {
    lcd.print("QR:");
    lcd.print(lastQR);
  } else {
    lcd.print("D:");
    lcd.print(lastDist);
    lcd.print("cm   ");
  }

  delay(200);
}