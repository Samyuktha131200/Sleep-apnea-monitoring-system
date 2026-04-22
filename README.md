# 😴 Sleep Apnea Monitor — Arduino Project

A DIY sleep monitor that detects snoring, low oxygen, and zero movement — then BUZZES you awake if something's wrong.

---

## 🧠 What Does It Do?

| Sensor | What it checks |
|--------|---------------|
| MAX30100 | IR light = oxygen levels in your blood |
| MPU6050 | Accelerometer = body movement |
| Sound Sensor | Microphone = snoring detection |
| Buzzer | Alarm = wakes you up if danger detected |

---

## ⚠️ Alert Triggers

- 🔴 **Low IR reading** → possible low oxygen (apnea warning)
- 😤 **Sound > 600** → snoring detected
- 🚨 **No movement + low IR** → WAKE UP alarm fires

---

## 🛒 Hardware You Need

- Arduino Uno (or compatible)
- MAX30100 Pulse Oximeter Sensor
- MPU6050 Accelerometer/Gyroscope
- Sound Sensor Module (analog)
- Buzzer
- Jumper wires + breadboard

---

## 🔌 Wiring

| Component | Arduino Pin |
|-----------|------------|
| MAX30100 SDA | A4 |
| MAX30100 SCL | A5 |
| MPU6050 SDA | A4 |
| MPU6050 SCL | A5 |
| Sound Sensor OUT | A0 |
| Buzzer | Pin 8 |
| All VCC | 3.3V or 5V |
| All GND | GND |

> Both MAX30100 and MPU6050 share the I2C bus (SDA/SCL) — that's totally fine!

---

## 💻 How To Upload The Code

1. Install [Arduino IDE](https://www.arduino.cc/en/software)
2. Open `sleep_monitor.ino`
3. Go to **Tools → Board** → select `Arduino Uno`
4. Go to **Tools → Port** → select your COM port
5. Hit the **Upload ▶** button
6. Open **Serial Monitor** (9600 baud) to see live readings

---

## 📊 Serial Monitor Output Example

```
IR: 32000 | Movement: 0.98 | Sound: 320
IR: 18500 | Movement: 0.02 | Sound: 712
Snoring detected!
WARNING: Low IR - possible apnea!
ALERT: No movement + low IR - wake up!
```

---

## 📁 Project Structure

```
sleep-apnea-monitor/
├── sleep_monitor.ino   ← main Arduino code
└── README.md           ← this file
```

---

## 🛠️ Libraries Used

- `Wire.h` — built into Arduino IDE (no install needed)

---

## 👤 Author

Made with ❤️ for better sleep monitoring.
