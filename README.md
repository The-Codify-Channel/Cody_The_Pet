# 🐱 Cody the Pet — ESP32-C3 Cyber-Cat Desktop Companion

**Cody the Pet** is an interactive mecha-cat desktop monitor by [The Codify Channel](https://github.com/The-Codify-Channel) built with an **ESP32-C3 SuperMini**. The original Cody reacts in real time to a Windows PC's CPU temperature and keyboard/mouse activity through a custom 2D procedural animation engine on a **1.8" 128x160** SPI TFT display.

This fork adapts the original project to an **ST7789** display and adds a **Linux**-based telemetry system, currently developed and tested on **Kubuntu 26.04.1 LTS (KDE Plasma Wayland)**.

---

## 🖥️ Linux Compatibility

The Linux telemetry implementation is designed for and tested on **KDE Plasma 6.6.7 Wayland**.

CPU temperature detection supports **AMD** (*k10temp*) and **Intel** (*coretemp*) hardware sensors. Availability depends on the system exposing the relevant sensor through Linux hwmon.

User idle detection uses *swayidle*.

Serial communication uses *PySerial*.

The systemd integration uses a per-user service; it *does not* require running the telemetry application as root, but *does* require per-user installation if your system has multiple users.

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

### 2. Setup the telemetry

#### Prerequisites:
Required for the telemetry system to work, and serial communication.

1. Install the required system packages:
   ```bash
   sudo apt install python3 python3-venv swayidle
   ```
2. Add your user account to the dialout group to enable serial port comms:
   ```bash
   sudo usermod -aG dialout "$USER"
   # Log out and back in for the group membership to update.
   ```

#### Option A: Temporary / Manual Setup
   Use this option is you just want to test Cody or run telemetry manually.
   The telemetry application will run in the terminal and stop when you exit it.
   
1. From the repo's pc-telmetry/ directory:
   ```bash
   # Create a Python virtual environment
   python3 -m venv .venv

   # Activate the environment
   source .venv/bin/activate

   # Install Python dependencies
   pip install -r requirements.txt

   # Start telemetry
   python telemetry.py
   ```
2. The environment and dependencies only need to be installed once. On subsequent runs, just use:
   ```bash
   cd pc-telemetry
   source .venv/bin/activate
   python telemetry.py
   ```

#### Option B: Persistent Install (systemd User Service)
   For regular use, the included installer sets up telemetry as a systemd service that starts at login.

1. From the repo root, run:
   ```bash
   chmod +x scripts/linux_install.sh
   ./scripts/linux_install.sh
   ```
2. The installer will:
      - Create a Python virtual environment in pc-telemetry/.venv if one doesn't already exist.
      - Install the required pyserial Python package.
      - **Generate a systemd user service using the repository's current installation path**.
      - Enable and start the service.
      
   *Note the systemd service is tied to the location of the repo directory at install. It will break if you move the directory after installation!*
   
   Once installed the telemetry service will start automatically on user login, and Cody will always work.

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
│   ├── telemetry.py          # Main Linux telemetry application
│   ├── cpu_temp.py           # CPU temperature detection (AMD / Intel)
│   ├── idle_state.py         # Wayland idle/activity monitoring
│   └── requirements.txt      # Python dependencies
├── scripts/
│   └── linux-install.sh      # Linux telemetry installer
├── systemd/
│   └── cody-telemetry.service.in  # systemd user service template
├── .gitignore
└── README.md
```
