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
## 🧩 Task Design

Each FreeRTOS task has a specific responsibility in the system.

### 1. `button_task`

- Reads the four physical buttons every 10 milliseconds.
- Uses software debounce to prevent accidental multiple readings from a single press.
- A button state must remain stable for five consecutive samples (50 milliseconds) before it is accepted.
- Sends a `fan_cmd_t` command with the source `SRC_BUTTON` to `fan_cmd_queue`.
- Continues working even when Wi-Fi or Firebase is unavailable.

### 2. `fan_task`

- Waits for incoming commands from `fan_cmd_queue`.
- Turns OFF all relay outputs before switching to another fan level.
- Waits 50 milliseconds before activating the selected relay. This provides a break-before-make switching interval.
- Activates the relay corresponding to the requested speed.
- Stores the current fan level and sends the updated level to `fan_pub_queue`.

This task is the **only task that directly controls the relay outputs**.

### 3. `cloud_task`

Handles communication between the ESP32 and Firebase.

Its main operations are:

1. Waits for the `WIFI_UP_BIT` event to confirm that Wi-Fi is connected.
2. Synchronizes the device time using SNTP for HTTPS certificate verification.
3. Publishes the current fan level to Firebase.
4. Signs in to Firebase when the authentication token is missing or about to expire.
5. Checks for updated fan commands from the web page.
6. Sends a `SRC_CLOUD` command to `fan_task` when a new fan level is requested.
7. Publishes updated fan levels to Firebase.

The HTTPS connection is kept open between requests to avoid performing a new TLS handshake for every poll.

---

## 🔄 Inter-Task Communication

The tasks communicate using FreeRTOS queues, an event group, and a shared variable.

| Mechanism | Communication | Purpose |
|---|---|---|
| `fan_cmd_queue` | `button_task` and `cloud_task` → `fan_task` | Sends requests to change the fan level. |
| `fan_pub_queue` | `fan_task` → `cloud_task` | Sends the latest fan level for publishing to Firebase. |
| `WIFI_UP_BIT` | Wi-Fi event handler → `cloud_task` | Indicates whether Wi-Fi is connected or disconnected. |
| `s_level` and `fan_get_level()` | `fan_task` → `cloud_task` | Provides the current fan level. |

### Queue Details

- **`fan_cmd_queue`** stores up to 8 `fan_cmd_t` commands.
- **`fan_pub_queue`** stores only 1 item and uses `xQueueOverwrite()` to keep the latest fan level.

Only the newest published fan level matters, so older values can be overwritten.

The `fan_task` is the only task that updates `s_level`, so a mutex is not needed for this shared variable.

### Preventing Command Conflicts

If a physical button is pressed while `cloud_task` is checking Firebase, the task checks `fan_pub_queue` before applying the value it just read.

This prevents an older Firebase command from overriding a newer physical button selection.

---
## 🔁 State Machine

The system uses a state machine to represent the current fan speed. The fan can be in one of four states: **Off, Low, Normal, or High**.

### Fan State Machine

```mermaid
stateDiagram-v2
    [*] --> Off

    Off --> Low : Level 33
    Off --> Normal : Level 66
    Off --> High : Level 100

    Low --> Off : Level 0
    Low --> Normal : Level 66
    Low --> High : Level 100

    Normal --> Off : Level 0
    Normal --> Low : Level 33
    Normal --> High : Level 100

    High --> Off : Level 0
    High --> Low : Level 33
    High --> Normal : Level 66
```

Any physical button press, web button selection, or supported voice command can request a change in fan speed. The `fan_task` processes the request and updates the relay outputs.

### Cloud Connection State

The cloud communication process also follows a sequence:

1. **Wait for Wi-Fi** – Waits until the ESP32 connects to the wireless network.
2. **Time Synchronization** – Synchronizes the device clock using SNTP.
3. **Firebase Sign-In** – Authenticates the ESP32 with Firebase.
4. **Ready** – Publishes fan updates and checks for new commands.
5. **Reconnect** – Returns to the connection process when Wi-Fi is lost.

This allows the ESP32 to manage cloud communication while keeping physical button control available.


If a physical button is pressed while `cloud_task` is checking Firebase, the task checks `fan_pub_queue` before applying the value it just read.

This prevents an older Firebase command from overriding a newer physical button selection.

---

## 📁 Repository Structure

The main project files are organized as follows:

```text
smart_fan/
├── platformio.ini          # PlatformIO configuration
├── CMakeLists.txt          # ESP-IDF build configuration
├── sdkconfig.defaults      # Default ESP-IDF settings
├── include/
│   └── secrets.h.example   # Wi-Fi and Firebase configuration template
├── src/
│   ├── main.c              # FreeRTOS tasks and fan control
│   ├── cloud.c             # Firebase communication
│   ├── cloud.h
│   └── fan_common.h        # Shared fan definitions
├── web/
│   └── index.html          # Web and voice control interface
├── docs/
│   ├── images/             # Project screenshots and photos
│   └── video/              # Demonstration video
├── test/                   # Reserved for unit tests
└── DEVLOG.md               # Development notes
```

---



## 📁 Repository Structure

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

## 🚀 Getting Started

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

## 🛠️ Building the Project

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

## 🖥️ Running the Wokwi Simulation (to be replace)

**Wokwi was not used in this project.**

The system was assembled and tested using physical components, including the ESP32, push buttons, and relay modules.

Hardware operation can be checked through the physical buttons, serial monitor, Firebase Realtime Database, and web interface.

---
## 🔍 Static Code Analysis

No static code analysis results are currently documented for this project.

The firmware was built using PlatformIO and ESP-IDF.

---
## ✅ Functional Verification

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
## 🛠️ Engineering Decisions

| Decision | Reason |
|---|---|
| Firebase Realtime Database | Used as an alternative to AWS cloud services. |
| Browser voice recognition | Avoided the need for a separate voice recognition module or Alexa integration. |
| Relay modules | Used to control the three fan speed outputs. |
| Active-low relay handling | Required because the relay modules activate when their input is LOW. |
| FreeRTOS tasks and queues | Separated button reading, relay control, and cloud communication. |
| Credentials excluded from Git | Prevents Wi-Fi and Firebase credentials from being exposed publicly. |

---

## ⚠️ Limitations

- **No Alexa integration:** Voice control is available through the browser only.
- **Browser compatibility:** Voice recognition is intended for supported browsers such as Chrome and Edge.
- **Internet requirement:** Web and cloud-based control require Wi-Fi and Firebase connectivity.
- **Hardware testing:** Relay switching was tested, but no actual fan or mains voltage was connected.
- **No automated unit tests:** The project currently focuses on hardware and functional testing.

---

## 🚀 Future Improvements

Possible improvements for future development include:

- Add automated unit tests for fan control and command handling.
- Perform static code analysis to check code quality.
- Add Firebase Hosting for easier web access.
- Improve cloud communication for faster command updates.
- Add Alexa integration as an alternative voice control method.
- Connect an actual fan using an appropriate and safely isolated switching circuit.

---

## 📚 References and Acknowledgments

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
