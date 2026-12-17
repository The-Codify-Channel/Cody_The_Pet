# 🐱 Cody the Pet — ESP32-C3 Cyber-Cat Desktop Companion

**Cody the Pet** is an interactive mecha-cat desktop monitor built with an **ESP32-C3 SuperMini**. The original Cody reacts in real time to your Windows PC's CPU temperature and keyboard/mouse activity through a custom 2D procedural animation engine on a **1.8" 128x160** SPI TFT display.
The goal of this fork is to adapt Cody to a **2" 240×320** display, and implement a telemetry monitoring system for **Linux**-based systems (developing on **Kubuntu 26.04.1 LTS**).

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
* **Display:** 2" SPI TFT LCD (`240×320`, ST7789 driver)

### Pinout Configuration (`firmware/include/Config.h`)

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
1. Open the `firmware/` folder in **VS Code** with the **PlatformIO** extension installed.
2. Connect your ESP32-C3 SuperMini via USB.
3. Click **PlatformIO: Upload** to compile and flash the firmware.

### 2. Run the PC Telemetry Script (Linux)
1. Install and run package to expose system telemetry (TBD)
2. Install the required Python packages:
   ```bash
   TBD
   ```
3. Configure the telemetry service to run on startup:
   ```bash
   sudo systemctl enable tbd.service
   ```

The script automatically detects the ESP32-C3 COM port (`VID 0x303A`) without triggering a board reset and streams packets in the format:
```text
T:<cpu_temp>,I:<idle_seconds>
```

---

## 📁 Project Structure

```text
Cody_The_Pet/
├── firmware/
│   ├── include/
│   │   ├── Animations.h      # Animation state function declarations
│   │   ├── CatRenderer.h     # Shared mecha-monitor chassis & HUD primitives
│   │   ├── Config.h          # Pin definitions, RGB565 palette, and thresholds
│   │   └── PetOS.h           # State machine & serial parser interface
│   ├── src/
│   │   ├── main.cpp          # Display initialization and main render loop
│   │   ├── PetOS.cpp         # State priority logic & PWM backlight controller
│   │   ├── CatRenderer.cpp   # Core vector/pixel rendering routines
│   │   ├── AnimWake.cpp      # Boot & greeting animation
│   │   ├── AnimNoData.cpp    # Disconnected / confused animation
│   │   ├── AnimAfk.cpp       # Deep sleep animation
│   │   ├── AnimChill.cpp     # Idle relaxed animation
│   │   ├── AnimWarming.cpp   # Moderate load animation
│   │   ├── AnimHeavy.cpp     # High load weightlifting animation
│   │   └── AnimOverheat.cpp  # Critical temperature panic animation
│   └── platformio.ini        # PlatformIO build configuration
├── pc-telemetry/
│   └── telemetry.py          # Windows host script (CPU temp + user idle time)
└── README.md
```
