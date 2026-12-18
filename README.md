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
## Project Overview

The **Voice-Controlled Smart Fan** is an IoT project developed using an ESP32-WROOM-32 (AZ-Delivery DevKit V4).

It allows users to control a fan through four physical buttons or a web interface with speed controls and browser-based voice commands.

The firmware is written in **C using ESP-IDF** and uses **FreeRTOS** to organize button handling, fan control, and cloud communication into separate tasks.

Firebase Realtime Database serves as the communication bridge between the ESP32 and the website, keeping the requested and reported fan levels synchronized.

This project is based on Chapter 12 of *Internet of Things with ESP32* by Packt Publishing. The original cloud implementation was adapted to use Firebase and browser speech recognition instead of AWS IoT Core, Lambda, and Alexa.


### Original Book vs. This Project

| Original Book | This Project |
|---|---|
| ESP-IDF firmware | Arduino framework with PlatformIO |
| AWS IoT Core Thing Shadow | Firebase Realtime Database |
| Lambda and Alexa skill | Web interface with browser speech recognition |
| Logic converter and three relays | Relay modules connected directly to ESP32 GPIO pins |

### Firebase Data Structure

The system uses two database paths to keep the fan command and actual device status organized:

| Database Path | Purpose |
|---|---|
| `/fan/desired` | Stores the requested fan level |
| `/fan/reported` | Stores the fan level reported by the ESP32 |

---
## Features

- **Button Control** – Select Off, Low (33%), Normal (66%), or High (100%).
- **Web Control** – Change fan speed through a browser-based interface.
- **Voice Control** – Use browser voice recognition to select fan speed.
- **Firebase Integration** – Synchronize commands and fan status.
- **FreeRTOS** – Manage button reading, fan control, and cloud communication through separate tasks.

---
## Project Objectives

- Develop an ESP32-based fan control system using ESP-IDF.
- Apply FreeRTOS tasks and queues for organized firmware execution.
- Control relay modules through GPIO pins.
- Connect the ESP32 to Firebase using HTTPS.
- Synchronize fan commands and status between the device and website.
- Implement browser-based voice control using the Web Speech API.
- Practice embedded-system debugging and IoT integration.

---
## System Architecture

The system consists of four main components: physical buttons, ESP32 firmware, relay modules, and a web application connected through Firebase.

### System Architecture Diagram

```mermaid
flowchart TD
    User[User]
    Buttons[Physical Buttons]
    Web[Web Interface]
    Voice[Browser Voice Recognition]
    Firebase[(Firebase Realtime Database)]
    ESP32[ESP32 - ESP-IDF and FreeRTOS]
    Relays[Relay Modules]
    Fan[Fan Speed Outputs]

    User --> Buttons
    User --> Web
    User --> Voice
    Voice --> Web

    Buttons --> ESP32
    Web <-->|HTTPS| Firebase
    Firebase <-->|HTTPS REST API| ESP32
    ESP32 --> Relays
    Relays --> Fan
```
### Fan Speed Mapping

| Fan Mode | Speed | Relay Output |
|---|---:|---|
| Off | 0% | All OFF |
| Low | 33% | Low relay ON |
| Normal | 66% | Normal relay ON |
| High | 100% | High relay ON |

> Only one speed relay is intended to be active at a time.

---
## FreeRTOS Architecture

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
### FreeRTOS Tasks

| Task | Priority | Stack Size | Responsibility |
|---|---:|---:|---|
| `button_task` | 5 | 4096 B | Reads four physical buttons every 10 ms and detects stable button presses. |
| `fan_task` | 5 | 4096 B | Controls the relay modules and updates the current fan level. |
| `cloud_task` | 4 | 12288 B | Handles Wi-Fi, SNTP, Firebase authentication, publishing, and polling. |

---
<p align="center">
  <img
    src="https://github.com/user-attachments/assets/7032852d-1c03-439b-af86-56b144f49dfc"
    alt="ESP32 Smart Fan hardware setup with LED indicators"
    width="800"
  />
</p>

<p align="center">
  <em>Actual hardware setup of the ESP32 Smart Fan Controller.</em>
</p>

## Hardware Components

All components were assembled and tested using actual hardware. No simulation was used.

| Component | Quantity | Description |
|---|---:|---|
| ESP32 WROOM-32 | 1 | AZ-Delivery DevKit V4 development board |
| Push Buttons | 4 | Buttons for fan speed selection |
| 2-Channel Relay Module | 1 | Controls two fan speed levels |
| 1-Channel Relay Module | 1 | Controls one fan speed level |
| Breadboard | 1 | Used for circuit assembly |
| Jumper Wires | As needed | Used for component connections |

> **Power Configuration:** Both relay modules receive power through the ESP32 VIN pin. All components share a common GND connection.

### GPIO Pin Configuration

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

---

## Task Design

Each FreeRTOS task has a specific responsibility.

| Task | Responsibility |
|---|---|
| `button_task` | Reads and detects physical button presses. |
| `fan_task` | Processes fan commands and controls relay outputs. |
| `cloud_task` | Handles Wi-Fi connection and Firebase communication. |

> The `fan_task` manages the relay outputs to ensure that the selected fan mode is applied.

---

## Inter-Task Communication

FreeRTOS queues and an event group allow tasks to exchange commands and connection status.

| Mechanism | Purpose |
|---|---|
| `fan_cmd_queue` | Sends fan commands to `fan_task`. |
| `fan_pub_queue` | Sends fan status updates to `cloud_task`. |
| `WIFI_UP_BIT` | Indicates that Wi-Fi is connected and cloud communication can proceed. |

> This keeps button handling, fan control, and cloud communication separate.

---
## State Machine

The system uses fan states to determine which relay should be activated.

### Fan State Machine

```mermaid
stateDiagram-v2
    [*] --> OFF
    OFF --> LOW: Low command
    OFF --> NORMAL: Normal command
    OFF --> HIGH: High command

    LOW --> NORMAL: Normal command
    LOW --> HIGH: High command
    LOW --> OFF: Off command

    NORMAL --> LOW: Low command
    NORMAL --> HIGH: High command
    NORMAL --> OFF: Off command

    HIGH --> NORMAL: Normal command
    HIGH --> LOW: Low command
    HIGH --> OFF: Off command
```

> Each command changes the fan to the selected mode, with only the corresponding speed relay active.

---

## Repository Structure

The project is located in `ch12/smart_fan/`, which contains the ESP32 firmware, Firebase configuration, web interface, and supporting files.

```text
ESP32_SmartFan/
├── README.md
├── .gitignore
├── smart_fan.fzz                # Circuit design file
├── common/                      # Shared libraries and components
├── ch12/
│   └── smart_fan/
│       ├── aws/                 # Original AWS-related files
│       ├── include/
│       │   ├── secrets.h.example
│       │   └── README
│       ├── lib/
│       │   └── README
│       ├── src/
│       │   ├── main.c           # Main application and FreeRTOS tasks
│       │   ├── cloud.c          # Firebase communication
│       │   ├── cloud.h
│       │   ├── fan_common.h     # Shared fan definitions
│       │   └── CMakeLists.txt
│       ├── web/
│       │   └── index.html       # Web and voice control interface
│       ├── test/
│       │   └── README
│       ├── platformio.ini       # PlatformIO configuration
│       ├── CMakeLists.txt
│       ├── sdkconfig.defaults
│       ├── firebase.json
│       └── DEVLOG.md
```
---

## Getting Started

### Requirements

- ESP32 WROOM-32 and the hardware components listed above
- Visual Studio Code with PlatformIO
- A 2.4 GHz Wi-Fi connection
- A Firebase project with Realtime Database enabled
- Google Chrome or Microsoft Edge for browser voice control

### 1. Configure Firebase

1. Create a project in the [Firebase Console](https://console.firebase.google.com/).
2. Enable **Realtime Database**.
3. Enable **Email/Password** under Firebase Authentication.
4. Create accounts for the ESP32 and web interface.
5. Register a web app to obtain the Firebase API key.

Set the following Realtime Database rules:

```json
{
  "rules": {
    "fan": {
      ".read": "auth != null",
      ".write": "auth != null"
    }
  }
}
```

These rules allow authenticated users to read and update the fan data.

### 2. Configure the ESP32

Copy `include/secrets.h.example` and rename the copy to `include/secrets.h`.

Update the configuration with your:

- Wi-Fi SSID and password
- Firebase API key
- Firebase Realtime Database host
- ESP32 Firebase account email and password

**Note:** Enter the database host without `https://` or a trailing slash. Do not upload `secrets.h` containing your credentials to GitHub.

### 3. Configure the Web Interface

Open `web/index.html` and replace `PASTE_YOUR_API_KEY` with your Firebase web API key.

Make sure the web interface uses the same Firebase project as the ESP32.

### 4. Connect the Hardware

Connect the buttons and relay modules according to the **Pin Configuration** section.

The relay modules are powered through the ESP32 VIN pin, with a shared GND connection.

---

## Building the Project

Open the project folder in Visual Studio Code with PlatformIO installed.

### 1. Build the Firmware

Run the following command in the project terminal:

```powershell
pio run
```

### 2. Upload to ESP32

Connect the ESP32 to your computer using a USB cable, then run:

```powershell
pio run -t upload
```

### 3. Monitor Serial Output

```powershell
pio device monitor
```

The serial monitor displays Wi-Fi connection, Firebase authentication, and fan control messages.

### 4. Run the Web Interface

From the project directory, start a local web server:

```powershell
cd web
python -m http.server 8000
```

Open the following address in Chrome or Edge:

**http://localhost:8000**

Sign in using the Firebase web account to control the fan through the web buttons or voice commands.

---

## Project Documentation

### 1. Button 1 – Fan Speed 0

This test verifies that pressing Button 1 sets the fan speed to 0 and updates Firebase accordingly.

<p align="center">

<h4 align="center">Terminal Output</h4>

</p>

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/06b42496-2fd6-4ce8-af67-48a9f358cc60"
    alt="Terminal log showing Button 1 pressed and fan level set to 0"
    width="700"
  />
</p>

<p align="center">
  <em>Terminal log confirming the fan level was set to 0 and published to Firebase.</em>
</p>

<p align="center">

<h4 align="center">Firebase Realtime Database</h4>

</p>

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/62a80a00-f7e5-4ad2-bc21-747ba7856346"
    alt="Firebase showing desired and reported fan values both set to 0"
    width="700"
  />
</p>

<p align="center">
  <em>Firebase desired and reported values are both updated to 0.</em>
</p>

### 2. Button 2 – Fan Speed 33

This test verifies that pressing Button 2 sets the fan speed to 33 and updates Firebase accordingly.

<h4 align="center">Terminal Output</h4>

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/78c2c52e-c69a-4d0a-b3d2-0901e85477c0"
    alt="Terminal output showing Button 2 pressed and fan level set to 33"
    width="700"
  />
</p>

<p align="center">
  <em>Terminal log confirming the fan level was set to 33 and published to Firebase.</em>
</p>

<h4 align="center">Firebase Realtime Database</h4>

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/7b94d1bc-b5f6-42a3-9680-61f03eb60d4d"
    alt="Firebase showing desired and reported fan values set to 33"
    width="700"
  />
</p>

<p align="center">
  <em>Firebase desired and reported values are both updated to 33.</em>
</p>

### 3. Button 3 – Fan Speed 66

This test verifies that pressing Button 3 sets the fan speed to 66 and updates Firebase accordingly.

<h4 align="center">Terminal Output</h4>

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/48049447-b50d-46b2-9fb8-4979f0a83b92"
    alt="Terminal output showing Button 3 pressed and fan level set to 66"
    width="700"
  />
</p>

<p align="center">
  <em>Terminal log confirming the fan level was set to 66 and published to Firebase.</em>
</p>

<h4 align="center">Firebase Realtime Database</h4>

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/33f294f6-d487-4849-9131-c270f2a0e4b6"
    alt="Firebase showing desired and reported fan values set to 66"
    width="700"
  />
</p>

<p align="center">
  <em>Firebase desired and reported values are both updated to 66.</em>
</p>

### 4. Button 4 – Fan Speed 100

This test verifies that pressing Button 4 sets the fan speed to 100 and updates Firebase accordingly.

<h4 align="center">Terminal Output</h4>

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/2f6e7de0-6c0f-42f9-87fa-74eb0f13c891"
    alt="Terminal output showing Button 4 pressed and fan level set to 100"
    width="700"
  />
</p>

<p align="center">
  <em>Terminal log confirming the fan level was set to 100 and published to Firebase.</em>
</p>

<h4 align="center">Firebase Realtime Database</h4>

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/4b3384bc-5838-44a6-abb2-1e03ab0f56f6"
    alt="Firebase showing desired and reported fan values set to 100"
    width="700"
  />
</p>

<p align="center">
  <em>Firebase desired and reported values are both updated to 100.</em>
</p>

### Web Dashboard

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/10453b9c-ddf9-4a37-a565-d71d2974965f"
    alt="ESP32 Smart Fan Controller web dashboard"
    width="500"
  />
</p>

<p align="center">
  <em>— Web interface for controlling the fan speed and monitoring its current status. —</em>
</p>
---

## Unit Testing

Host-native unit tests are used to verify hardware-independent application logic without requiring the physical ESP32.

Run the tests using:

```powershell
pio test -e native
```

The project includes 10 test cases covering fan control and cloud-related logic:

| Test Suite | Test Cases | Coverage |
|:---|:---:|:---|
| `test_fan` | 4 | Fan level normalization, button level mapping, relay level mapping, and fan level validation |
| `test_fan` (Cloud) | 6 | JSON string extraction, token and expiration value retrieval, missing keys, invalid JSON, output buffer validation, and empty values |
| **Total** | **10** | **All tests passed** |

### Test Results

**Recorded Result: 10 test cases passed successfully.**

The screenshot below shows the successful execution of all 10 native unit tests.

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/2341af00-0441-496d-9d6e-eabb337e299b"
    alt="Terminal output showing all 10 native unit tests passing"
    width="850"
  />
</p>

<p align="center">
  <em>Successful execution of all 10 host-native unit tests.</em>
</p>

---

## Static Code Analysis

Static code analysis is performed using PlatformIO's `pio check` command with Cppcheck to identify potential coding issues, unused functions, and code quality concerns.

Run the analysis using:

```powershell
pio check -e az-delivery-devkit-v4
```

### Analysis Results

**Recorded Result: Static code analysis completed successfully with 0 high, 0 medium, and 3 low-severity findings.**

| Metric | Result |
|:---|:---:|
| Analysis Tool | Cppcheck |
| High Severity | 0 |
| Medium Severity | 0 |
| Low Severity | 3 |
| Overall Status | PASSED |

### Analysis Evidence

The screenshot below shows the successful execution of static code analysis using Cppcheck.

<p align="center">
  <img
    src="https://github.com/user-attachments/assets/f98d7310-b73e-414b-b8cf-470a3d4b84ca"
    alt="Cppcheck static code analysis results"
    width="850"
  />
</p>

<p align="center">
  <em>Successful static code analysis using PlatformIO and Cppcheck.</em>
</p>
---
## Functional Verification

The following tests were performed based on the project's hardware testing records.

| Test | Expected Result | Status |
|---|---|---|
| Power-up | All relays remain OFF | Pass |
| Physical button control | Correct fan level is selected | Pass |
| Relay switching | Only the selected relay activates | Pass |
| Relay operation | No buzzing sound during switching | Pass |
| Web button control | Relays respond to web commands | Pass |
| Physical-to-web synchronization | Web page displays the selected level | Pass |
| Voice command: "set fan to 50" | Fan selects Normal (66%) | Pass |
| Other voice commands | High, increase, and Off commands work | Pass |

**Note:** Testing verified relay switching and control behavior. No actual fan or mains voltage was connected.

---
## Engineering Decisions

| Decision | Reason |
|---|---|
| Firebase Realtime Database | Used as an alternative to AWS cloud services. |
| Browser voice recognition | Avoided the need for a separate voice recognition module or Alexa integration. |
| Relay modules | Used to control the three fan speed outputs. |
| Active-low relay handling | Required because the relay modules activate when their input is LOW. |
| FreeRTOS tasks and queues | Separated button reading, relay control, and cloud communication. |
| Credentials excluded from Git | Prevents Wi-Fi and Firebase credentials from being exposed publicly. |

---

## Limitations

- **No Alexa integration:** Voice control is available through the browser only.
- **Browser compatibility:** Voice recognition is intended for supported browsers such as Chrome and Edge.
- **Internet requirement:** Web and cloud-based control require Wi-Fi and Firebase connectivity.
- **Hardware testing:** Relay switching was tested, but no actual fan or mains voltage was connected.
- **No automated unit tests:** The project currently focuses on hardware and functional testing.

---

## Future Improvements

Possible improvements for future development include:

- Add automated unit tests for fan control and command handling.
- Perform static code analysis to check code quality.
- Add Firebase Hosting for easier web access.
- Improve cloud communication for faster command updates.
- Add Alexa integration as an alternative voice control method.
- Connect an actual fan using an appropriate and safely isolated switching circuit.

---

## References and Acknowledgments

### References

- *Internet of Things with ESP32* – Packt Publishing, Chapter 12.
- [ESP-IDF Programming Guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/)
- [Firebase Realtime Database Documentation](https://firebase.google.com/docs/database)
- [Firebase Authentication Documentation](https://firebase.google.com/docs/auth)
- [MDN Web Speech API](https://developer.mozilla.org/en-US/docs/Web/API/Web_Speech_API)
- [PlatformIO Documentation](https://docs.platformio.org/)

### Acknowledgments

This project was based on Chapter 12 of *Internet of Things with ESP32* by Packt Publishing.

AI assistants, including Claude and ChatGPT, were used for assistance with debugging, understanding concepts, and preparing the project documentation.

All hardware connections, implementation, and testing were performed by the student.
