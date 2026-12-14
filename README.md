# 🐱 Cody the Pet — ESP32-C3 Cyber-Cat Desktop Companion

**Cody the Pet** is an interactive mecha-cat desktop monitor built with an **ESP32-C3 SuperMini** and a **1.8" SPI TFT display (128×160)**. Cody reacts in real time to your PC's CPU temperature and keyboard/mouse activity through a custom 2D procedural animation engine.

Created for the **[Codify YouTube channel](https://github.com/The-Codify-Channel)**.

---

## ✨ Features & Animation States

Cody dynamically switches between 7 animated states based on live telemetry sent from your PC:

| State | Trigger Condition | Visual Behavior |
| :--- | :--- | :--- |
| **Wake** | Power-on / Serial `'w'` command | Boot sequence, stretching yawn, and waving mecha-paw |
| **No Data (`?`)** | No telemetry for > 1.4 seconds | Confused expression, floating `?`, scanning LED, and thinking paw |
| **Chill** | CPU `< 50°C` & active user | Smooth eye tracking, double blinks, happy purring (`^ ^`), and live bezel ECG |
| **AFK (Sleep)** | Idle `≥ 120s` & CPU `< 50°C` | Closed eyes, anime cheek blush, breathing sleep bubble, `Zzz`, and PWM screen dimming |
| **Warming** | CPU `50°C – 70.9°C` | Focused "lock-in" gaze, mini thermal bar, temple sweat drop, and faster ECG |
| **Heavy Load** | CPU `71°C – 89.9°C` | Mecha-paws lifting a glowing barbell, panting, strain marks, and flying sweat |
| **Overheat** | CPU `≥ 90°C` | Panic tremor, red strobe flash, screaming expression, and bottom pixel flames |

---

## 🛠️ Hardware & Wiring

### Components
* **Microcontroller:** ESP32-C3 SuperMini
* **Display:** 1.8" SPI TFT LCD (`128×160`, ST7735 driver)

### Pinout Configuration (`include/Config.h`)

| TFT Pin | ESP32-C3 GPIO | Function |
| :--- | :--- | :--- |
| `VCC` | `3.3V` | Power |
| `GND` | `GND` | Ground |
| `CS` | `GPIO 7` | SPI Chip Select |
| `DC` | `GPIO 3` | Data / Command |
| `RST` | `GPIO 5` | Hardware Reset |
| `MOSI` (SDA) | `GPIO 6` | SPI Data |
| `SCLK` (SCK) | `GPIO 4` | SPI Clock |
| `BL` (LED) | `GPIO 10` | Backlight (PWM brightness control) |

---

## 🚀 Getting Started

### 1. Flash the ESP32-C3 Firmware
1. Open the firmware folder in **VS Code** with the **PlatformIO** extension installed.
2. Connect your ESP32-C3 SuperMini via USB.
3. Click **PlatformIO: Upload** to compile and flash the firmware.

### 2. Run the PC Telemetry Script (Windows)
1. Install and run **[LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor)** as **Administrator** so Windows WMI can expose live CPU package temperatures.
2. Install the required Python dependencies:
   ```bash
   py -m pip install pyserial wmi
