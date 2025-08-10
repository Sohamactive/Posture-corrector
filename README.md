# Arduino Posture Corrector

A simple posture correction system using an **MPU6050 accelerometer/gyroscope** and a **buzzer**.  
The device monitors your body’s tilt and alerts you when your posture deviates beyond a threshold angle.

---

## 📷 Project Images

### Circuit Schematic
![Circuit Schematic](Screenshot 2025-08-10 174317.png) <!-- Replace with your schematic image file -->

### Wiring Diagram
![Wiring Diagram](Screenshot 2025-08-10 174339.png) <!-- Replace with your wiring diagram image file -->

### Final Prototype
![Final Prototype](Circuit In Case.png) <!-- Replace with your prototype photo -->

---

## 🛠 Components Used
- Arduino Uno (or compatible board)
- MPU6050 accelerometer + gyroscope module
- Piezo buzzer
- 3.7V Li-ion battery
- XL6009 Boost Converter (3.7V → ~7V for Arduino)
- Charging Module BQ001A
- On/Off switch
- Breadboard or perfboard
- Jumper wires

---

## 🔌 Wiring Connections

| MPU6050 Pin | Arduino Uno Pin |
|-------------|-----------------|
| VCC         | 5V              |
| GND         | GND             |
| SDA         | A4              |
| SCL         | A5              |

**Buzzer**: Positive to Digital Pin 9, Negative to GND.

---

## ⚙️ How It Works
1. On startup, the MPU6050 calibrates for **3 seconds** while you maintain a correct posture.
2. The system stores the **initial angles** as your "good posture" baseline.
3. If your posture deviates beyond the set threshold (default: **15° on Y-axis**), the buzzer beeps.
4. Correcting your posture silences the buzzer.

---

## 📜 Arduino Code
The main sketch is in [`posture-corrector.ino`](posture-corrector.ino).  
It uses the **MPU6050_light** library for easy sensor reading.

---

## 🔧 Setup Instructions
1. Clone this repository:
   ```bash
   git clone https://github.com/Sohamactive/Posture-corrector.git
