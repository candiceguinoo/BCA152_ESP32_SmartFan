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
---
### How It Works

1. **Physical Buttons** – Users can select the desired fan speed directly using the buttons.
2. **ESP32 Firmware** – Processes commands and controls the relay modules.
3. **Relay Modules** – Switch the corresponding fan speed level.
4. **Firebase** – Stores the requested and reported fan levels.
5. **Web Interface** – Allows users to control the fan through buttons or voice commands.

### ☁️ Firebase Data Structure

Firebase stores two important values:

| Data | Description |
|---|---|
| `/fan/desired` | Fan level requested by the user. |
| `/fan/reported` | Actual fan level applied by the ESP32. |

The ESP32 uses the Firebase REST API for authentication, reading commands, and publishing updates.

The ESP32 uses the Firebase REST API for authentication, reading commands, and publishing updates.

### 🔌 Fan Speed Mapping

| Fan Level | Active Relay |
|---|---|
| Off (0%) | None |
| Low (33%) | Module A – Relay 1 |
| Normal (66%) | Module A – Relay 2 |
| High (100%) | Module B – Relay 1 |

**Note:** A physical button press updates both `desired` and `reported` values to prevent older cloud commands from overriding manual changes.

---
## ⚙️ FreeRTOS Architecture

The project uses three FreeRTOS tasks to separate button handling, fan control, and cloud communication. This allows the physical controls to remain responsive even while the ESP32 communicates with Firebase.

### Task Architecture Diagram

```mermaid
flowchart LR
    BT[button_task] -->|fan_cmd_t| CQ[(fan_cmd_queue)]
    CT[cloud_task] -->|Cloud Commands| CQ
    CQ --> FT[fan_task]
    FT -->|GPIO Signals| R[Relay Modules]
    FT -->|Updated Level| PQ[(fan_pub_queue)]
    PQ --> CT
    WE[Wi-Fi Event Handler] -->|WIFI_UP_BIT| CT
```
### 📋 FreeRTOS Tasks

| Task | Priority | Stack Size | Responsibility |
|---|---:|---:|---|
| `button_task` | 5 | 4096 B | Reads four physical buttons every 10 ms and detects stable button presses. |
| `fan_task` | 5 | 4096 B | Controls the relay modules and updates the current fan level. |
| `cloud_task` | 4 | 12288 B | Handles Wi-Fi, SNTP, Firebase authentication, publishing, and polling. |

### Task Responsibilities

**1. `button_task`**

- Reads the four physical buttons every 10 ms.
- Uses software debounce to prevent false button presses.
- Requires five consecutive stable samples (50 ms).
- Sends a `fan_cmd_t` command to `fan_cmd_queue`.
- Continues working even without Wi-Fi or Firebase connectivity.

**2. `fan_task`**

- Receives commands from `fan_cmd_queue`.
- Switches all relays OFF before activating another relay.
- Waits 50 ms before activating the selected relay.
- Updates the current fan level.
- Sends the latest level to `fan_pub_queue`.

**3. `cloud_task`**

- Waits for Wi-Fi connectivity through `WIFI_UP_BIT`.
- Synchronizes system time using SNTP.
- Authenticates with Firebase.
- Publishes the current fan level.
- Reads the desired fan level from Firebase.
- Sends cloud commands to `fan_task` when an update is detected.
- Reconnects and authenticates again when necessary.

The cloud task has a larger stack because HTTPS and TLS operations require additional memory.

---

## 🔄 Inter-Task Communication

The tasks communicate using FreeRTOS queues and an event group.

| Mechanism | Communication | Purpose |
|---|---|---|
| `fan_cmd_queue` (8 items) | `button_task` and `cloud_task` → `fan_task` | Sends requests to change the fan level. |
| `fan_pub_queue` (1 item) | `fan_task` → `cloud_task` | Stores the latest fan level for Firebase publishing. |
| `WIFI_UP_BIT` | Wi-Fi event handler → `cloud_task` | Indicates Wi-Fi connection status. |
| `s_level` and `fan_get_level()` | `fan_task` → `cloud_task` | Provides the current fan level. |

**Important:** The publication queue uses `xQueueOverwrite()` because only the latest fan level needs to be published. Older values can be replaced.

The firmware also checks for pending physical button commands before applying a cloud update. This prevents outdated Firebase values from overriding newer manual commands.

---

## 🔌 Hardware Components

All components were assembled and tested using actual hardware. No simulation was used.

| Component | Quantity | Description |
|---|---:|---|
| ESP32 WROOM-32 | 1 | AZ-Delivery DevKit V4 development board |
| Push Buttons | 4 | Buttons for fan speed selection |
| 2-Channel Relay Module | 1 | Controls two fan speed levels |
| 1-Channel Relay Module | 1 | Controls one fan speed level |
| Breadboard | 1 | Used for circuit assembly |
| Jumper Wires | As needed | Used for component connections |

### 📍 GPIO Pin Configuration

| ESP32 Pin | Connection | Function |
|---|---|---|
| GPIO19 | Button 1 | Off |
| GPIO18 | Button 2 | Low (33%) |
| GPIO5 | Button 3 | Normal (66%) |
| GPIO21 | Button 4 | High (100%) |
| GPIO32 | Module A IN1 | Low relay |
| GPIO33 | Module A IN2 | Normal relay |
| GPIO25 | Module B IN1 | High relay |
| VIN | Relay Modules VCC | Power supply for the relay modules |
| GND | Common GND rail | Shared ground |

### ⚡ Hardware Notes

- Both relay modules receive 5 V through their VCC pins.
- All buttons connect between their assigned GPIO pins and GND.
- Internal ESP32 pull-up resistors are enabled, so external pull-up resistors are not required.
- The relay modules use active-low inputs.
- Module B IN2 is not used.
- All components share a common ground.

**Safety Note:** No actual fan or mains voltage was connected during testing. Only the relay switching behavior was verified.

---
