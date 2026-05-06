# RFID Based Door Lock System 🔐

## Overview

This project is a smart RFID-based door lock system built using Arduino UNO, RC522 RFID module, Servo Motor, I2C LCD Display, and Buzzer.
The system grants access only to authorized RFID cards/tags and provides visual as well as audio feedback for authentication.

---

# ✨ Features

* RFID authentication system
* Servo motor door lock mechanism
* LCD display status messages
* Buzzer indication for access granted/denied
* Easy RFID card registration
* Simple and low-cost smart security project

---

# 🛠 Components Used

* Arduino UNO
* RC522 RFID Reader
* Servo Motor
* I2C LCD Display
* Buzzer
* RFID Cards/Tags
* Jumper Wires
* Breadboard

---

# ⚙️ Working

1. RFID card/tag is scanned.
2. Arduino reads the UID.
3. If UID matches authorized cards:

   * Servo motor unlocks the door
   * LCD displays **“Access Granted”**
   * Buzzer gives success indication
4. If UID is invalid:

   * Door remains locked
   * LCD displays **“Access Denied”**
   * Buzzer alerts unauthorized access

---

# ▶️ How to Run

1. Install Arduino IDE.
2. Install required libraries:

   * MFRC522
   * Servo
   * LiquidCrystal_I2C
3. Connect all components properly.
4. Upload `setupnewdeviceUIDs.ino`.
5. Register RFID card/tag.
6. Upload `doorlocksystem.ino`.
7. Scan RFID card to unlock.

---

# 📂 Files

## 📁 Code

* `doorlocksystem.ino` → Main RFID door lock system code
* `setupnewdeviceUIDs.ino` → Displays and registers new RFID card UIDs on LCD

---

## 🔌 Circuit

* Circuit Connections
* Circuit Diagram

---

## 🎥 Working Video

* RFID-DLS Working Demo

---

# 🎯 Applications

* Smart Home Security
* Office Access System
* Locker Security
* College Lab Security
* Attendance Systems

---

# 🚀 Future Improvements

* ESP32 WiFi Integration
* Mobile App Control
* Face Recognition
* Cloud Database Logging
* Fingerprint Authentication

---

# 👨‍💻 Author

Hetaansh Sanghvi

---
