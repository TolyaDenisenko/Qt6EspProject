/*
 * ESP32 Control — 1 реле + 2 сервопривода + ICM-20948 IMU
 * Библиотеки: ESP32Servo, SparkFun ICM-20948 (v1.3.2), WebSockets, ArduinoJson
 */
#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <HerkulexServo.h>

// #include <Wire.h>
// #include <ICM_20948.h>




// ====== Wi-Fi AP ======
const char* AP_SSID = "NucleoPower";
const char* AP_PASSWORD = "12345678";
IPAddress apIP(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

// ====== Пины Herculex servo ======
#define RELAY_PIN 25

#define PIN_SW_RX  16
#define PIN_SW_TX  17
#define SERVO_ID_A 253
HerkulexServoBus herkulex_bus(Serial2);
HerkulexServo    servo_a(herkulex_bus, SERVO_ID_A);

// // ====== ICM-20948 ======
// ICM_20948_I2C myICM;
// #define ICM_AD0_VAL 0  // Измените на 1, если пин AD0 подтянут к VCC

// struct IMUData {
//   float ax = 0, ay = 0, az = 0;
//   float gx = 0, gy = 0, gz = 0;
//   float temp = 0;
// } imu;

// ====== Объекты ======
WebSocketsServer webSocket(81);
Preferences prefs;
// Servo servo1, servo2;

void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length);
// ====== Состояния ======
bool relayState = false;
int servo1Angle = 90;
int servo2Angle = 90;

// Флаги для неблокирующего управления
int targetServo1 = 90;
int targetServo2 = 90;
bool updateServo1 = false;
bool updateServo2 = false;

// ====== Инициализация IMU ======
// bool initIMU() {
//   Wire.begin(21, 22); // SDA=21, SCL=22
//   Wire.setClock(400000);
  
//   myICM.begin(Wire, ICM_AD0_VAL);
//   if (myICM.status != ICM_20948_Stat_Ok) {
//     Serial.println("❌ ICM-20948 not found!");
//     return false;
//   }
//   Serial.println("✅ ICM-20948 initialized");
//   return true;
// }

// ====== Чтение IMU (v1.3.2: значения уже в физических единицах) ======
// void readIMU() {
//   if (myICM.dataReady()) {
//     myICM.getAGMT();
//     imu.ax = myICM.accX();
//     imu.ay = myICM.accY();
//     imu.az = myICM.accZ();
//     imu.gx = myICM.gyrX();
//     imu.gy = myICM.gyrY();
//     imu.gz = myICM.gyrZ();
//     imu.temp = myICM.temp();
//   }
// }

// ====== NVS Сохранение/Загрузка ======
void saveState() {
  prefs.putBool("relay", relayState);
  prefs.putInt("s1", servo1Angle);
  prefs.putInt("s2", servo2Angle);
}

void loadState() {
  relayState = prefs.getBool("relay", false);
  servo1Angle = prefs.getInt("s1", 90);
  servo2Angle = prefs.getInt("s2", 90);
  
  targetServo1 = servo1Angle;
  targetServo2 = servo2Angle;
  
  digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
  if (servo_a.getID()) servo_a.setPosition(servo1Angle);
  if (servo_a.getID()) servo_a.setPosition(servo2Angle);
}

// ====== Setup ======
void setup() {
  Serial.begin(115200);
  Serial2.begin(115200);
  prefs.begin("control", false);
 
  //initIMU();
  Serial.printf("ID MOTOR: %d", servo_a.getID());
  servo_a.setTorqueOn();
  servo_a.setLedColor(HerkulexLed::Yellow);
 // servo_a.enablePositionControlMode();
  servo_a.setPosition(512, 1);
  herkulex_bus.update();

  

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  loadState();

  WiFi.softAPConfig(apIP, apIP, subnet);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  
  Serial.println("\n✅ AP started!");
  Serial.print("📡 IP: "); Serial.println(WiFi.softAPIP());

  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  Serial.println("🟢 Ready!");
}

// ====== WebSocket Events ======
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if (type != WStype_TEXT) return;

  String msg = String((char*)payload);
  msg.trim();

  if (msg.startsWith("RELAY:")) {
    relayState = (msg.substring(6).toInt() != 0);
    digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
    if(relayState){
      servo_a.setTorqueOff();
      
      // servo_a.s
    }else{
      servo_a.setTorqueOn();
      
    }
    saveState();
  }
  else if (msg.startsWith("S1:")) {
    targetServo1 = constrain(msg.substring(3).toInt(), 0, 1023);
    updateServo1 = true; // Флаг для loop()
    servo1Angle = targetServo1;
    saveState();
  }
  else if (msg.startsWith("S2:")) {
    targetServo2 = constrain(msg.substring(3).toInt(), 0, 1023);
    updateServo2 = true;
    servo2Angle = targetServo2;
    saveState();
  }
  else if (msg == "RESET") {
    relayState = false;
    digitalWrite(RELAY_PIN, LOW);
    targetServo1 = 90; updateServo1 = true; servo1Angle = 90;
    targetServo2 = 90; updateServo2 = true; servo2Angle = 90;
    //servo_a.setTorqueOn();
    
    saveState();
  }
}

// ====== Loop ======
void loop() {
  
  webSocket.loop();
 // readIMU();

  // 🔴 Неблокирующее движение сервоприводов
  if (updateServo1) { servo_a.setPosition(targetServo1,targetServo2); updateServo1 = false; herkulex_bus.update();}
   if (updateServo2) { 
    // servo_a.setPosition(targetServo2); 
    updateServo2 = false; }

  // Отправка статуса каждые 100 мс
  static unsigned long lastSend = 0;
  if (millis() - lastSend > 100) {
    StaticJsonDocument<300> doc;
    doc["relay"] = relayState ? 1 : 0;
    doc["s1"] = servo1Angle;
    doc["s2"] = servo2Angle;
    doc["ax"] = servo_a.getRawPosition();
    //doc["ay"] = imu.ay; doc["az"] = imu.az;
    // doc["gx"] = imu.gx; doc["gy"] = imu.gy; doc["gz"] = imu.gz;
    //doc["temp"] = imu.temp;
    
    String json;
    serializeJson(doc, json);
    webSocket.broadcastTXT(json);
    lastSend = millis();
  }
  delay(2);
}