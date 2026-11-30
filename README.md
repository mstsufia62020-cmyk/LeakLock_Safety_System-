# LeakLock_Safety_System-
An Arduino-based smart gas detection and safety shutoff system.

# 🛡️ LeakLock Safety System
### LPG Leakage Detection · Auto-Regulator Shutoff · Electrical Power Cutoff

> **"Because a loud alarm isn't enough when a gas valve needs to be closed and electrical sparks need to be stopped."**

---

## 📖 Introduction & Abstract

**LeakLock** is an intelligent, low-cost (< 2,000 BDT) embedded safety suite designed to detect LPG gas leaks early and prevent residential, commercial, and industrial explosions without requiring human intervention. 

Using an **Arduino Uno R3** microcontroller paired with an **MQ-5 gas sensor**, the system continuously monitors ambient air quality. Unlike standard detectors that only sound a passive alarm, LeakLock triggers three simultaneous protective actions the moment gas levels cross a critical threshold (`300 PPM`):
1. **Alerts occupants** via an acoustic buzzer, status LED, and real-time OLED readout.
2. **Mechanically shuts off the gas supply** by rotating a servo-coupled regulator valve to `180°`.
3. **Eliminates ignition sources** by tripping a Normally Closed (`NC`) relay to cut main electrical power.

---

## 🛑 Problem Domain: Hazard Analysis

Conventional gas alarms leave a dangerous gap between detection and disaster prevention due to three core hazards:

* **Invisible Threat (Heavier-Than-Air Pooling):** Liquefied Petroleum Gas (LPG — Propane/Butane) is heavier than air. Rather than dispersing upward, leaked gas sinks and pools silently along kitchen and factory floors until concentrations reach the Lower Explosive Limit (LEL).
* **Secondary Ignition Risk:** Most devastating gas explosions are not caused by the leak itself—they happen after gas has pooled, when an unsuspecting person flips a light switch or an appliance creates a tiny electrical spark.
* **The Response Gap:** Existing consumer detectors only emit an audible beep. If a leak occurs while residents are asleep, away from home, or unable to react immediately, a passive alarm cannot stop gas flow or prevent ignition.

---

## 🎯 Project Objectives

* **Real-Time Environmental Monitoring:** Display continuous gas concentration levels (`PPM`) and clear system states on an I2C OLED screen.
* **Autonomous Valve Isolation:** Eliminate human delay and panic by mechanically closing the LPG regulator the instant a leak is detected.
* **Zero-Spark Ignition Prevention:** Immediately cut electrical power to monitored sockets and appliances upon leak detection to remove spark sources.
* **Accessible Affordability:** Engineer a reliable, always-on safety system under **2,000 BDT** for widespread household adoption.

---

## ⚙️ Proposed Solution Methodology (3-Layer Architecture)

LeakLock processes environmental hazards through three synchronized operational layers:

1. **01 · Sensing Layer:** The **MQ-5 gas sensor** (specifically tuned for LPG and Propane) continuously polls ambient air and converts gas concentration into an analog voltage signal (`0–1023`) read via pin `A0`.
2. **02 · Logic Layer:** The **Arduino Uno** compares live sensor readings against the safety threshold (`300`) every cycle, instantaneously distinguishing between **Safe State** (`< 300`) and **Danger State** (`≥ 300`).
3. **03 · Actuation Layer:** When a leak is confirmed, the microcontroller executes all physical countermeasures simultaneously—triggering visual/audible warnings, rotating the shutoff servo, and opening the power relay.

---

## 🧩 Core System Modules & Logic

### Core Module 1 — Detection & Alerting
* **Components:** MQ-5 Gas Sensor, Piezo Buzzer, Red Status LED, `128x64` I2C OLED Display.
* **Behavior:** Continuously tracks gas levels and updates the OLED screen (`SAFE / NO DANGER` vs. `DANGER! / EXIT NOW`). When gas hits `≥ 300`, the Red LED turns `OFF` to indicate an unsafe condition and the buzzer pulses rapidly at `2000 Hz`.

### Core Module 2 — Mechanical Isolation
* **Components:** Servo Motor (`SG90` for prototype testing / `MG996R` high-torque servo coupled to the LPG regulator knob).
* **Behavior:** Remains idle at `0°` (`OPEN`) during normal operation so gas flows freely. Upon leak detection, the servo rotates to `180°` (`OFF`), physically turning the regulator knob to stop gas flow at the source.

### Core Module 3 — Spark Prevention Logic
* **Components:** 5V Single-Channel Relay Module wired in a **Normally Closed (`NC`)** configuration on the monitored area's main electrical line.
* **Behavior:** Allows normal electrical power during safe monitoring (`RELAY LOW`). The instant gas exceeds the threshold, the Arduino energizes the relay (`RELAY HIGH`) to open the circuit, cutting power to switches and appliances so no electrical spark can ignite the gas.

### State Logic Summary

| System State | Condition | OLED Output | Red LED | Buzzer | Servo Valve | 5V Relay (Power) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **🟢 Safe State** | `Gas Value < 300` | `SAFE` / `NO DANGER` | `ON` (`HIGH`) | Silent | `0°` (Open) | `LOW` (Power ON) |
| **🚨 Danger State** | `Gas Value >= 300` | `DANGER!` / `EXIT NOW` | `OFF` (`LOW`) | `2000 Hz` Pulse | `180°` (Closed) | `HIGH` (Power Cut) |

---

## 🛠️ Hardware Components & Pin Mapping

### Bill of Materials
1. Arduino Uno R3
2. MQ-5 Gas Sensor Module
3. Servo Motor (`SG90` / `MG996R` with regulator coupler)
4. 5V Single-Channel Relay Module
5. `0.96"` SSD1306 I2C OLED Display (`128x64`)
6. Piezo Buzzer
7. 5mm Red LED + `220Ω` Current-Limiting Resistor
8. Breadboard & Jumper Wires

### Firmware Pinout (`LeakLock.ino`)
* **MQ-5 Analog Out:** `A0`
* **5V Relay Signal:** Digital Pin `6`
* **Red Status LED:** Digital Pin `7`
* **Servo PWM Signal:** Digital Pin `9`
* **Piezo Buzzer:** Digital Pin `13`
* **OLED Display (I2C):** `SDA` $\rightarrow$ `A4`, `SCL` $\rightarrow$ `A5` (Address `0x3C`)

---

## 🚀 Getting Started

1. **Install Libraries:** In the **Arduino IDE**, open **Sketch > Include Library > Manage Libraries...** and install `Adafruit_GFX` and `Adafruit_SSD1306` (`Wire.h` and `Servo.h` are built-in).
2. **Upload Code:** Open `LeakLock.ino`, select **Arduino Uno** and your active **COM Port** under **Tools**, and click **Upload**.
3. **Monitor Output:** Open the Serial Monitor at `9600 baud` to view live gas readings alongside the OLED telemetry screen.

---

## 🌍 Practical Applications

* **Residential:** Apartments, smart kitchens, and household LPG cylinder setups.
* **Commercial:** Restaurant kitchens, bakeries, catering facilities, and hotel boiler rooms.
* **Industrial:** Chemical storage rooms, LPG distribution centers, and gas-equipped workshops.

---

## ⚠️ System Limitations & Deployment Considerations

* **Sensor Burn-In & Warm-Up:** The MQ-5 heating element requires a 24–48 hour initial burn-in for peak calibration accuracy, plus a brief warm-up period after power-on.
* **Placement Height:** Because LPG is denser than air and sinks, the sensor should be mounted **1.0 to 1.5 meters** from the floor or gas cylinder; large open spaces require multiple sensor nodes.
* **Power Continuity:** Since the system relies on external power to monitor during normal conditions, pairing the Arduino with a **9V battery backup or mini-UPS** is recommended so protection continues during grid outages.

---

## 🔮 Future Scope

* **GSM / SMS Emergency Alerts:** Integrating a GSM module to automatically text homeowners and local fire services during an active leak.
* **IoT Mobile Dashboard:** Adding Wi-Fi connectivity (ESP8266/ESP32) for remote PPM monitoring and mobile push notifications.
* **Spark-Proof Exhaust Integration:** Automatically activating an explosion-proof ventilation fan to expel pooled gas safely outdoors.
