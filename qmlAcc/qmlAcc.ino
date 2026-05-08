/*
 * ESP32 Control — 1 реле + 2 сервопривода + ICM-20948 IMU
 * Библиотеки: ESP32Servo, SparkFun ICM-20948, WebSockets, ArduinoJson
 */

#include <WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <ICM_20948.h>

// ====== Настройки AP ======
const char* AP_SSID = "NucleoPower";
const char* AP_PASSWORD = "12345678";
IPAddress apIP(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

// ====== Пины ======
#define RELAY_PIN 25
#define SERVO1_PIN 18
#define SERVO2_PIN 19

// ====== ICM-20948 ======
ICM_20948_I2C myICM;
//#define ICM_AD0_VAL 0  // 0 или 1 — зависит от подключения пина AD0

struct IMUData {
  float ax = 0, ay = 0, az = 0;  // Акселерометр (g)
  float gx = 0, gy = 0, gz = 0;  // Гироскоп (°/s)
  float temp = 0;  // Температура (°C)
  float mx = 0, my = 0, mz = 0;           //Магнитометр    
} imu;

// ====== Объекты ======
WebSocketsServer webSocket(81);
Preferences prefs;
Servo servo1, servo2;

// ====== Состояния ======
bool relayState = false;
int servo1Angle = 90;
int servo2Angle = 90;


long targetPosition = 0;


// Флаги для неблокирующего управления серво
int targetServo1 = 90;
int targetServo2 = 90;
bool updateServo1 = false;
bool updateServo2 = false;

// ====== Инициализация IMU ======
bool initIMU() {
  Wire.begin(21, 22);  // SDA=21, SCL=22 (ESP32)
  Wire.setClock(400000);
  
  myICM.begin();
  
  if (myICM.status != ICM_20948_Stat_Ok) {
    Serial.println("❌ ICM-20948 not found!");
    return false;
  }
  
  Serial.println("✅ ICM-20948 initialized");
  return true;
}

void saveState() {
  prefs.putBool("relay", relayState);
  prefs.putLong("pos", targetPosition);
 
}
// ====== Чтение IMU ======
// ====== Чтение IMU (исправлено для v1.3.2) ======
void readIMU() {
  if (myICM.dataReady()) {
    myICM.getAGMT();  // Обновляет внутренние данные
    
    // 🔴 ВНИМАНИЕ: В v1.3.2 значения УЖЕ в физических единицах!
    // Не нужно умножать на диапазоны!
    
    // Акселерометр (уже в g)
    imu.ax = myICM.accX();
    imu.ay = myICM.accY();
    imu.az = myICM.accZ();
    
    // Гироскоп (уже в °/с)
    imu.gx = myICM.gyrX();
    imu.gy = myICM.gyrY();
    imu.gz = myICM.gyrZ();
    
    // Магнитометр (уже в µT)
    imu.mx = myICM.magX();
    imu.my = myICM.magY();
    imu.mz = myICM.magZ();
    
    // Температура (уже в °C)
    imu.temp = myICM.temp();
  }
}

void loadState() {
  relayState = prefs.getBool("relay", false);
  servo1Angle = prefs.getInt("s1", 90);
  servo2Angle = prefs.getInt("s2", 90);
  
  targetServo1 = servo1Angle;
  targetServo2 = servo2Angle;
  
  digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
  if (servo1.attached()) servo1.write(servo1Angle);
  if (servo2.attached()) servo2.write(servo2Angle);
}

// ====== Setup ======
void setup() {
  Serial.begin(115200);
  prefs.begin("control", false);

  // Инициализация IMU
  initIMU();

  // Сервоприводы
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  servo1.write(90);
  servo2.write(90);

  // Реле
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  loadState();

  // WiFi AP
  WiFi.softAPConfig(apIP, apIP, subnet);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  
  Serial.println("\n✅ AP started!");
  Serial.print("📡 IP: "); Serial.println(WiFi.softAPIP());

  // WebSocket
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  
  Serial.println("🟢 Ready!");
}

// ====== WebSocket Events ======
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if (type != WStype_TEXT) return;

  String msg = String((char*)payload);
  msg.trim();

  // Реле
  if (msg.startsWith("RELAY:")) {
    relayState = (msg.substring(6).toInt() != 0);
    digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
    saveState();
  }
  // Серво 1: "S1:45" → угол 0-180
  else if (msg.startsWith("S1:")) {
    targetServo1 = constrain(msg.substring(3).toInt(), 0, 180);
    updateServo1 = true;  // Флаг: двигать в loop()
    servo1Angle = targetServo1;
    saveState();
  }
  // Серво 2: "S2:120" → угол 0-180
  else if (msg.startsWith("S2:")) {
    targetServo2 = constrain(msg.substring(3).toInt(), 0, 180);
    updateServo2 = true;
    servo2Angle = targetServo2;
    saveState();
  }
  // Сброс
  else if (msg == "RESET") {
    relayState = false;
    digitalWrite(RELAY_PIN, LOW);
    targetServo1 = 90; updateServo1 = true; servo1Angle = 90;
    targetServo2 = 90; updateServo2 = true; servo2Angle = 90;
    saveState();
  }
}

// ====== Loop ======
void loop() {
  webSocket.loop();

  // Чтение IMU
  readIMU();

  // 🔴 Неблокирующее управление серво (в loop, не в колбэке!)
  if (updateServo1) {
    servo1.write(targetServo1);
    updateServo1 = false;
  }
  if (updateServo2) {
    servo2.write(targetServo2);
    updateServo2 = false;
  }

  // Отправка данных каждые 100 мс (10 Гц)
  static unsigned long lastSend = 0;
  if (millis() - lastSend > 100) {
    
    StaticJsonDocument<300> doc;
    
    doc["relay"] = relayState ? 1 : 0;
    doc["s1"] = servo1Angle;
    doc["s2"] = servo2Angle;
    
    // IMU данные
    doc["ax"] = imu.ax;
    doc["ay"] = imu.ay;
    doc["az"] = imu.az;
    doc["gx"] = imu.gx;
    doc["gy"] = imu.gy;
    doc["gz"] = imu.gz;
    doc["temp"] = imu.temp;
    
    String json;
    serializeJson(doc, json);
    webSocket.broadcastTXT(json);
    
    lastSend = millis();
  }
  
  delay(2);
}