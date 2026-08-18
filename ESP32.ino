#define BLYNK_TEMPLATE_ID "TMPL3095XHEzB"
#define BLYNK_TEMPLATE_NAME "smart bin"
#define BLYNK_AUTH_TOKEN "mePg52A-c1FxD51v-SM7xljEYCKLMcvr"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <HTTPClient.h>
#include <BlynkSimpleEsp32.h>
#include "HX711.h"
#include <ESP32Servo.h>
#include <time.h>

// WIFI
char ssid[] = "abhi";
char pass[] = "12345678";

// FIREBASE
String firebaseHost = "https://smartdustbinsystem-abe2b-default-rtdb.firebaseio.com";

// ULTRASONIC
#define LEVEL_TRIG 5
#define LEVEL_ECHO 18
#define LID_TRIG 14
#define LID_ECHO 27

// OTHER
#define HX_DT 4
#define HX_SCK 19
#define LID_SERVO 13

// OBJECTS
HX711 scale;
Servo lidServo;
BlynkTimer timer;

// SETTINGS
const float EMPTY_DISTANCE = 10;
const float FULL_DISTANCE = 3;
const float PERSON_DISTANCE = 15;

// VEHICLE TIME
const int VEHICLE_HOUR = 5;
const int VEHICLE_MINUTE = 49;

// TIME
const char* ntpServer = "pool.ntp.org";
const long gmtOffset = 19800;

// VARIABLES
float level = 0;
float weight = 0;

bool lidActive = false;
unsigned long lidStartTime = 0;

bool binAlert = false;
bool preAlert = false;
bool arrivalAlert = false;

String statusMsg = "Your dust bin is empty";
String vehicleMsg = "No vehicle alert";

// --------------------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(LEVEL_TRIG, OUTPUT);
  pinMode(LEVEL_ECHO, INPUT);
  pinMode(LID_TRIG, OUTPUT);
  pinMode(LID_ECHO, INPUT);

  scale.begin(HX_DT, HX_SCK);
  scale.set_scale(7050);
  scale.tare();

  lidServo.attach(LID_SERVO);
  lidServo.write(0); // closed

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  configTime(gmtOffset, 0, ntpServer);

  timer.setInterval(200L, lidControl);       // fast detection
  timer.setInterval(2000L, sensorTask);      // data update
  timer.setInterval(60000L, sendChart);
  timer.setInterval(3600000L, sendFirebase);
  timer.setInterval(30000L, vehicleAlert);

  Serial.println("System Ready");
}

// --------------------------------------------------
void loop() {
  Blynk.run();
  timer.run();
}

// --------------------------------------------------
float readUltrasonic(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long d = pulseIn(echo, HIGH, 30000);
  if (d == 0) return -1;

  return d * 0.034 / 2;
}

// --------------------------------------------------
// 🔥 LID CONTROL (MAIN LOGIC)
// --------------------------------------------------
void lidControl() {

  float distance = readUltrasonic(LID_TRIG, LID_ECHO);

  // OPEN LID (compulsory)
  if (distance > 0 && distance < PERSON_DISTANCE && !lidActive) {
    Serial.println("Object detected → Opening lid");

    lidServo.write(90);     // open
    lidActive = true;
    lidStartTime = millis();
  }

  // CLOSE LID AFTER 10 SEC (compulsory)
  if (lidActive && millis() - lidStartTime >=1000) {
    Serial.println("10 sec completed → Closing lid");

    lidServo.write(0);      // close
    lidActive = false;
  }
}

// --------------------------------------------------
void sensorTask() {

  float levelDist = readUltrasonic(LEVEL_TRIG, LEVEL_ECHO);

  if (levelDist > 0) {
    if (levelDist > EMPTY_DISTANCE) levelDist = EMPTY_DISTANCE;
    if (levelDist < FULL_DISTANCE) levelDist = FULL_DISTANCE;

    level = ((EMPTY_DISTANCE - levelDist) / (EMPTY_DISTANCE - FULL_DISTANCE)) * 100;

    if (level > 100) level = 100;
    if (level < 0) level = 0;
  }

  weight = scale.get_units(5);
  if (weight < 0) weight = 0;

  if (level > 80)
    statusMsg = "Your dust bin is filled, please make a note of it!";
  else if (level > 50)
    statusMsg = "Your dust bin is getting filled";
  else
    statusMsg = "Your dust bin is empty";

  Blynk.virtualWrite(V1, level);
  Blynk.virtualWrite(V2, weight*15.209);
  Blynk.virtualWrite(V4, statusMsg);
  Blynk.virtualWrite(V5, vehicleMsg);

  if (level > 80 && !binAlert) {
    Blynk.logEvent("bin_full", statusMsg);
    binAlert = true;
  }
  if (level < 70) binAlert = false;

  Serial.print("Level: ");
  Serial.print(level);
  Serial.print(" Weight: ");
  Serial.println(weight);
}

// --------------------------------------------------
void sendChart() {
  Blynk.virtualWrite(V3, weight);
}

// --------------------------------------------------
void vehicleAlert() {
  struct tm t;
  if (!getLocalTime(&t)) return;

  int now = t.tm_hour * 60 + t.tm_min;
  int target = VEHICLE_HOUR * 60 + VEHICLE_MINUTE;

  if (now == target - 15 && !preAlert) {
    vehicleMsg = "Vehicle arriving in 15 minutes";
    Blynk.logEvent("vehicle_alert", vehicleMsg);
    preAlert = true;
  }

  if (now == target && !arrivalAlert) {
    vehicleMsg = "Hurry up! Vehicle arrived";
    Blynk.logEvent("vehicle_alert", vehicleMsg);
    arrivalAlert = true;
  }

  if (now == target + 10) {
    vehicleMsg = "No vehicle alert";
  }

  if (t.tm_hour == 0 && t.tm_min == 1) {
    preAlert = false;
    arrivalAlert = false;
  }
}

// --------------------------------------------------
void sendFirebase() {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  String url = firebaseHost + "/data.json";

  String json = "{";
  json += "\"level\":" + String(level) + ",";
  json += "\"weight\":" + String(weight) + ",";
  json += "\"status\":\"" + statusMsg + "\",";
  json += "\"vehicle\":\"" + vehicleMsg + "\"}";

  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  http.PUT(json);
  http.end();

  Serial.println("Firebase updated");
}