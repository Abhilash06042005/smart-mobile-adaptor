#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- LCD ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- Pins ----------------
const int trigPin = 2;
const int echoPin = 3;
const int relayPin = 4;

const int voltagePin = A0;
const int currentPin = A1;

// ---------------- Settings ----------------
const float distanceThreshold = 20.0;  // cm

// Voltage calibration
const float voltageScale = 20.52;

// ACS712 5A sensor
const float ACS_SENSITIVITY = 0.185;   // V/A
const float ACS_ZERO_VOLTAGE = 2.50;   // V

// ---------------- Read average ADC ----------------
float readAverage(int pin, int samples = 20)
{
  long sum = 0;

  for (int i = 0; i < samples; i++)
  {
    sum += analogRead(pin);
    delay(2);
  }

  return sum / (float)samples;
}

// ---------------- Read distance ----------------
float readDistance()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Timeout after 30 ms
  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0)
  {
    return -1;
  }

  float distance = duration * 0.0343 / 2.0;

  return distance;
}

// ---------------- Read voltage ----------------
float readVoltage()
{
  float adcValue = readAverage(voltagePin);

  float voltage = (adcValue / 1023.0) * voltageScale;

  // Remove very small readings/noise
  if (voltage < 0.5)
  {
    voltage = 0;
  }

  return voltage;
}

// ---------------- Read current ----------------
float readCurrent()
{
  float adcValue = readAverage(currentPin);

  float sensorVoltage = (adcValue / 1023.0) * 5.0;

  // ACS712 current calculation
  float current = (sensorVoltage - ACS_ZERO_VOLTAGE)
                  / ACS_SENSITIVITY;

  // Remove negative current and noise
  if (current < 0.05)
  {
    current = 0;
  }

  // Limit according to expected load
  if (current > 2.8)
  {
    current = 0;
  }

  return current;
}

// ---------------- Setup ----------------
void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(relayPin, OUTPUT);

  // Relay initially OFF
  digitalWrite(relayPin, HIGH);

  // LCD initialization
  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("System Starting");

  delay(2000);

  lcd.clear();
}

// ---------------- Main Loop ----------------
void loop()
{
  // -------- Distance --------
  float distance = readDistance();

  // -------- Relay control --------
  if (distance > 0 && distance < distanceThreshold)
  {
    // Object detected
    digitalWrite(relayPin, LOW);
  }
  else
  {
    // No object
    digitalWrite(relayPin, HIGH);
  }

  // -------- Voltage --------
  float voltage = readVoltage();

  // -------- Current --------
  float current = readCurrent();

  // -------- Power --------
  float power = voltage * current;

  // -------- LCD Display --------
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(voltage, 2);

  lcd.print(" I:");
  lcd.print(current, 2);

  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print(power, 2);
  lcd.print(" W");

  delay(500);
}
