# 🔌 Smart Mobile Adaptor

A smart, multi-mode mobile charging system that lets you select between **Fast Charging**, **Slow Charging**, and **Timer-Based Charging** via a web interface — with real-time monitoring and safety features.

> **Academic Project** — B.Tech in Electrical & Electronics Engineering  
> CMR College of Engineering & Technology, Hyderabad (2024–25)

---

## 🧠 Overview

Traditional phone chargers are dumb — they keep drawing power even when no device is connected and offer no control over charging speed. This project solves that by building an **intelligent charging adaptor** with:

- **ESP32** — hosts a Wi-Fi web interface for selecting charging modes
- **Arduino Nano** — handles device detection (ultrasonic sensor), power monitoring, and relay control
- **Real-time LCD display** — shows voltage, current, and power consumption
- **Automatic cut-off** — stops power when no device is detected or timer expires

---

## ✨ Features

| Feature | Description |
|---------|-------------|
| ⚡ **Fast Charging** | Full power delivery for quick charging |
| 🐢 **Slow Charging** | Reduced current for battery health & safety |
| ⏱️ **Timer-Based Charging** | Set a countdown (hours + minutes) — auto shut-off when time's up |
| 📱 **Device Detection** | Ultrasonic sensor detects phone presence; cuts power if phone is removed |
| 📊 **Real-Time Monitoring** | Voltage, current & power displayed on a 16×2 I2C LCD |
| 🌐 **Web Interface** | Control everything from any browser on the same Wi-Fi network |
| 🔒 **Auto Power Cut-off** | Relay disconnects the adapter when no device is detected or timer ends |
| 🔧 **CC-CV Regulation** | XL4015 module ensures constant current / constant voltage charging |

---

## 🧰 Hardware Used

| Component | Purpose |
|-----------|---------|
| **ESP32** | Wi-Fi web server & relay control |
| **Arduino Nano** | Sensor reading, power monitoring & LCD |
| **Ultrasonic Sensor (HC-SR04)** | Detect phone presence |
| **ACS712 Current Sensor** | Measure charging current |
| **Voltage Divider** | Measure charging voltage |
| **16×2 I2C LCD** | Display real-time readings |
| **XL4015 CC-CV Module** | Regulate charging current & voltage |
| **5-Channel Relay Module** | Switch between charging modes |
| **Mobile Charger Adaptor** | Power source |

---

## 🖥️ Web Interface Controls

The ESP32 hosts a simple web page that lets you:

- **Select Mode** — Fast / Slow / Timer
- **Set Timer** — Choose hours & minutes, then start
- **View Countdown** — Progress bar shows remaining time
- **Reset** — Stop charging and reset relays
- **Live Relay Status** — See which relays are ON/OFF

![Web Interface Preview](https://img.shields.io/badge/UI-Web%20Dashboard-blue)

---

## ⚙️ How It Works

```
                ┌─────────────────────┐
                │   Mobile Charger     │
                │      Adaptor         │
                └─────────┬───────────┘
                          │
                ┌─────────▼───────────┐
                │   XL4015 CC-CV      │
                │   Regulator         │
                └─────────┬───────────┘
                          │
                ┌─────────▼───────────┐
                │   5-Ch Relay Module  │◄──── ESP32 (Web UI)
                └─────────┬───────────┘
                          │
                ┌─────────▼───────────┐
                │   Phone (via USB)   │
                └─────────────────────┘

    Arduino Nano ───► Ultrasonic Sensor (presence detection)
                  ───► ACS712 + Voltage Divider (power monitoring)
                  ───► 16×2 LCD (display)
```

1. **ULTRASONIC SENSOR** checks if a phone is within 20 cm
2. If **phone detected** → relay stays ON (power flows)
3. If **no phone** → relay cuts off power (saves energy)
4. **ESP32** serves a web page — user selects charging mode
5. Relays switch to deliver **fast**, **slow**, or **timer** mode
6. **Nano** reads voltage & current → displays on LCD
7. On **timer expiry**, power is automatically cut off

---

## 🧪 Results & Performance

- ✅ Successfully switches between three charging modes
- ✅ Ultrasonic presence detection works reliably within 20 cm range
- ✅ Real-time voltage & current readings match expected values
- ✅ Timer-based auto cut-off stops charging accurately
- ✅ Web interface responsive on mobile & desktop browsers
- ⚠️ Sensor range limited — works best when phone is placed directly in front

---

## 🚀 Future Enhancements

- 📱 **Mobile App** (Bluetooth / Blynk) instead of web interface
- 🧠 **Adaptive charging algorithm** based on battery level
- ☁️ **Cloud monitoring** with data logging
- 📷 **Camera-based device detection** for broader range
- 🔋 **Support for multiple devices** simultaneously

---

## 🛠️ Getting Started

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software)
- ESP32 board package installed
- Required libraries: `LiquidCrystal_I2C`, `ESPAsyncWebServer`, `ArduinoJson`

### Upload Code

1. **ESP32** — Open `esp32_code.ino`, update Wi-Fi credentials, upload
2. **Arduino Nano** — Open `nano_code.ino`, upload via USB

### Connect & Use

1. Power the system — the ESP32 connects to Wi-Fi
2. Open the IP address shown in Serial Monitor in any browser
3. Select your charging mode & enjoy smart charging!

---

## 👨‍🎓 Team

| Name | Roll No |
|------|---------|
| **A. Abhilash** | 23H51A0202 |
| **G. Vyshnavi** | 23H51A0217 |
| **B. Praveen** | 24H55A0204 |
| **P. Sathya Chaithanya** | 23H51A0238 |

**Under the Guidance of:** Dr. G. Devadasu — HOD, Dept. of EEE, CMRCET

---

## 📚 References

- [IEEE](https://www.ieee.org/)
- [Tinkercad](https://www.tinkercad.com/)
- [Wokwi Arduino/ESP32 Simulator](https://wokwi.com/)

---

<p align="center">
  <strong>⭐ Star this repo if you found it useful!</strong>
</p>