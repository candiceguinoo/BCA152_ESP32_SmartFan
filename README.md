<div align="center">

# 🌬️ Voice-Controlled Smart Fan

### ESP32 · ESP-IDF · FreeRTOS · Firebase

An IoT-based fan controller that lets users adjust fan levels through physical buttons, a web interface, and browser-based voice commands.

<br>

![ESP-IDF](https://img.shields.io/badge/ESP--IDF-Framework-red?logo=espressif)
![FreeRTOS](https://img.shields.io/badge/FreeRTOS-Real--Time%20OS-blue)
![Firebase](https://img.shields.io/badge/Firebase-Realtime%20Database-orange?logo=firebase)
![PlatformIO](https://img.shields.io/badge/PlatformIO-Embedded%20Development-orange?logo=platformio)
![Language](https://img.shields.io/badge/Language-C-blue)

</div>

---
## 📖 Project Overview

The **Voice-Controlled Smart Fan** is an IoT project developed using an ESP32-WROOM-32 (AZ-Delivery DevKit V4).

It allows users to control a fan through four physical buttons or a web interface with speed controls and browser-based voice commands.

The firmware is written in **C using ESP-IDF** and uses **FreeRTOS** to organize button handling, fan control, and cloud communication into separate tasks.

Firebase Realtime Database serves as the communication bridge between the ESP32 and the website, keeping the requested and reported fan levels synchronized.

This project is based on Chapter 12 of *Internet of Things with ESP32* by Packt Publishing. The original cloud implementation was adapted to use Firebase and browser speech recognition instead of AWS IoT Core, Lambda, and Alexa.


### 🔄 Original Book vs. This Project

| Original Book | This Project |
|---|---|
| ESP-IDF firmware | Arduino framework with PlatformIO |
| AWS IoT Core Thing Shadow | Firebase Realtime Database |
| Lambda and Alexa skill | Web interface with browser speech recognition |
| Logic converter and three relays | Relay modules connected directly to ESP32 GPIO pins |

### ☁️ Firebase Data Structure

The system uses two database paths to keep the fan command and actual device status organized:

| Database Path | Purpose |
|---|---|
| `/fan/desired` | Stores the requested fan level |
| `/fan/reported` | Stores the fan level reported by the ESP32 |

---
## ✨ Features

- **Fan Control:** Four physical buttons and four fan speed levels (Off, Low, Normal, and High).
- **Web Interface:** Control fan levels through buttons and browser-based voice commands.
- **Firebase Integration:** Realtime synchronization of desired and reported fan levels.
- **FreeRTOS:** Separate tasks for button handling, fan control, and cloud communication.
- **Relay Control:** Active-low relay switching with break-before-make operation.
- **Wi-Fi and HTTPS:** Secure communication between the ESP32 and Firebase.

---
## 🎯 Project Objectives

- Develop an ESP32-based fan control system using ESP-IDF.
- Apply FreeRTOS tasks and queues for organized firmware execution.
- Control relay modules through GPIO pins.
- Connect the ESP32 to Firebase using HTTPS.
- Synchronize fan commands and status between the device and website.
- Implement browser-based voice control using the Web Speech API.
- Practice embedded-system debugging and IoT integration.

---
## 🏗️ System Architecture

The system consists of four main components: physical buttons, ESP32 firmware, relay modules, and a web application connected through Firebase.

### System Architecture Diagram

```mermaid
flowchart LR
    Buttons[4 Physical Buttons] --> ESP32[ESP32 Firmware]
    ESP32 -->|GPIO Signals| Relays[Relay Modules]
    ESP32 <-->|Wi-Fi / HTTPS REST| Firebase[Firebase Realtime Database]
    Web[Web Interface<br/>Buttons and Voice] <-->|HTTPS| Firebase
```
