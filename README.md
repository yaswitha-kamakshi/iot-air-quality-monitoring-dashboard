<div align="center">

# 🌍 IoT-Based Air Quality & Pollution Monitoring Dashboard

**Real-time air quality sensing → MQTT → live dashboard → smart alerts**

![ESP32](https://img.shields.io/badge/ESP32-Wokwi_Simulation-blue?logo=espressif)
![MQTT](https://img.shields.io/badge/Protocol-MQTT-660066?logo=mqtt)
![Node-RED](https://img.shields.io/badge/Dashboard-Node--RED-red?logo=nodered)
![Status](https://img.shields.io/badge/Status-Working-brightgreen)

</div>

---

## 📖 Overview

This project is an end-to-end **Internet of Things (IoT)** air quality monitoring system.
An ESP32 reads environmental data, publishes it over **MQTT**, and a **Node-RED**
dashboard shows live gauges, a PM2.5 trend chart and an **Air Quality Index (AQI)**.
When pollution crosses a safe limit, the system raises an **alert**.

The whole system runs as a **software-only simulation** — no physical hardware needed. 💻

## ✨ Features

- 📡 Real-time data over MQTT (every 5 seconds)
- 🌫️ PM2.5 and PM10 monitoring
- 🧪 Gas index monitoring (MQ-135 stand-in)
- 🌡️ Temperature and 💧 humidity (DHT22)
- 📊 Live gauges and PM2.5 trend chart
- 🏷️ AQI calculation using India's **CPCB (NAQI)** breakpoints
- 🚨 Smart alerts (PM2.5 > 100 µg/m³ or gas index > 250) with a 15-minute cooldown
- 💡 Alert LED on the simulated device

## 🏗️ Architecture

```
 DHT22 + Pot (Gas) + Pot (PM2.5)
              │
              ▼
        ESP32 (Wokwi)
              │  JSON over MQTT
              ▼
   HiveMQ Broker (broker.hivemq.com)
              │
              ▼
     Node-RED (AQI + alerts)
        │            │
        ▼            ▼
  Live Dashboard   Alert (debug / email / Telegram)
```

## 🧰 Tech Stack

| Layer | Tool |
|---|---|
| 🔌 Microcontroller | ESP32 (simulated in Wokwi) |
| 📟 Sensors | DHT22, potentiometers standing in for MQ-135 and SDS011 |
| 📨 Messaging | MQTT via HiveMQ public broker |
| 🖥️ Dashboard | Node-RED + node-red-dashboard |
| 💻 Language | C++ (Arduino framework), JavaScript |

## 📸 Screenshots

### 🔧 Wokwi – Firmware and live output
![Wokwi firmware and serial output](screenshots/01_wokwi_firmware_and_serial.png)

### 📡 Wokwi – WiFi and MQTT connected, JSON published
![Serial monitor showing MQTT connected](screenshots/02_wokwi_serial_monitor_mqtt_ok.png)

### 🔀 Node-RED – Flow with alerts in the debug panel
![Node-RED flow and alerts](screenshots/03_nodered_flow_and_alerts.png)

### 🟢 Dashboard – Normal conditions
![Dashboard normal](screenshots/04_dashboard_normal.png)

### 🔴 Dashboard – Severe pollution (AQI 416)
![Dashboard severe pollution](screenshots/05_dashboard_severe_pollution.png)

## 📂 Project Structure

```
IoT_Air_Quality_Monitoring/
├── 01_Documentation/        📄 Plan, report template
├── 02_Hardware_Simulation/  🔌 sketch.ino, diagram.json, libraries.txt
├── 03_NodeRED/              🖥️ air_quality_flow.json, aqi_function.js
├── 04_Optional_Extras/      ➕ multi-node simulator, email / ThingSpeak notes
├── 05_Screenshots/          📸 Project screenshots
└── README.md
```

## 🚀 How to Run

1. 🌐 Open Wokwi, create an **ESP32** project, and paste `sketch.ino`, `diagram.json` and `libraries.txt`. Press ▶ **Play**.
2. 📦 Install Node.js, then run `npm install -g --unsafe-perm node-red`.
3. ▶️ Start Node-RED with `node-red` and install the palette package **node-red-dashboard**.
4. 📥 In Node-RED choose **Menu → Import** and select `03_NodeRED/air_quality_flow.json`, then click **Deploy**.
5. 🔗 Make sure the MQTT topic in `sketch.ino` matches the topic in the Node-RED **Air node**.
6. 📊 Open **http://localhost:1880/ui**.

## 🧪 Test Scenarios

| Scenario | How to trigger | Expected result |
|---|---|---|
| 🟢 Normal air | Both potentiometers low | AQI Good, no alert |
| 🔴 High PM2.5 | Raise the PM2.5 pot | AQI Poor to Severe, alert, LED on |
| 🧪 Gas spike | Raise the gas pot above ~250 | Alert fires |
| 🌡️ Hot room | Change the DHT22 temperature | Temperature gauge follows |

**Sample results from testing:**

| PM2.5 | Gas | AQI | Category |
|---|---|---|---|
| 290 | 481 | 416 | Severe |
| 215.5 | 320 | 373 | Very Poor |

## 🧮 AQI Formula

`AQI = ((Ihi − Ilo) / (Chi − Clo)) × (C − Clo) + Ilo`

Example: PM2.5 = 290 falls in the 250–500 band, which maps to AQI 400–500, so AQI = (100 ÷ 250) × (290 − 250) + 400 = **416** (Severe).

## ⚠️ Limitations

- 🎛️ Sensor values are **simulated** with potentiometers; real MQ-135 warm-up, drift and calibration are not modelled.
- 🌫️ SDS011 UART frame parsing is not exercised in the simulation.
- 📈 AQI uses instantaneous values; the official AQI uses 24-hour averages.
- 🔓 The HiveMQ public broker is for testing only. Use TLS and authentication in production.

## 🔮 Future Scope

- 🔧 Real sensors (SDS011, MQ-135, DHT22) with a weatherproof enclosure
- 📱 Telegram / email / SMS alerts
- ☁️ ThingSpeak or InfluxDB long-term storage
- 🗺️ Multi-node network with a map view
- 🤖 TinyML forecasting of pollution trends

## 👤 Author

| | |
|---|---|
| **Name** | `Your Name` |
| **Role** | `Student / Developer` |
| **Institution** | `Your College / Organization` |
| **Email** | `your.email@example.com` |
| **GitHub** | [`github.com/your-username`](https://github.com/your-username) |
| **LinkedIn** | [`linkedin.com/in/your-profile`](https://linkedin.com/in/your-profile) |

## 🙏 Acknowledgements

- 🧪 [Wokwi](https://wokwi.com) for the ESP32 simulator
- 📨 [HiveMQ](https://www.hivemq.com) for the public MQTT broker
- 🔴 [Node-RED](https://nodered.org) and node-red-dashboard
- 🏛️ CPCB (India) for the National AQI breakpoints

## 📜 License

Released for educational use. Add a license of your choice (for example MIT) before publishing.

<div align="center">

⭐ If you found this useful, consider giving the repo a star! ⭐

</div>
