import ctypes
import json
import time
import urllib.request
import serial
import serial.tools.list_ports
import wmi

BAUD_RATE = 115200
ESPRESSIF_VID = 0x303A


class LASTINPUTINFO(ctypes.Structure):
    _fields_ = [
        ("cbSize", ctypes.c_uint),
        ("dwTime", ctypes.c_uint),
    ]


def get_idle_seconds():
    # Query Windows last keyboard/mouse input timestamp
    lii = LASTINPUTINFO()
    lii.cbSize = ctypes.sizeof(LASTINPUTINFO)
    if ctypes.windll.user32.GetLastInputInfo(ctypes.byref(lii)):
        tick_now = ctypes.windll.kernel32.GetTickCount()
        elapsed_ms = (tick_now - lii.dwTime) & 0xFFFFFFFF
        return int(elapsed_ms // 1000)
    return 0


def find_esp_port():
    ports = serial.tools.list_ports.comports()
    for port in ports:
        if port.vid == ESPRESSIF_VID:
            return port.device
    for port in ports:
        if "USB Serial" in (port.description or ""):
            return port.device
    return None


def open_serial_no_reset(port):
    ser = serial.Serial()
    ser.port = port
    ser.baudrate = BAUD_RATE
    ser.timeout = 1
    ser.dtr = False
    ser.rts = False
    ser.open()
    return ser


def _parse_lhm_json(node):
    text = (node.get("Text") or "").lower()
    val_str = node.get("Value") or ""

    if ("cpu package" in text or "core max" in text or "cpu core" in text) and "distance" not in text:
        if "°c" in val_str.lower():
            try:
                return float(val_str.split()[0].replace(",", "."))
            except ValueError:
                pass

    for child in node.get("Children", []):
        res = _parse_lhm_json(child)
        if res is not None:
            return res
    return None


def get_cpu_temp():
    # Try LibreHardwareMonitor web server first if enabled
    try:
        with urllib.request.urlopen("http://localhost:8085/data.json", timeout=0.5) as resp:
            data = json.loads(resp.read().decode("utf-8"))
            temp = _parse_lhm_json(data)
            if temp is not None:
                return temp
    except Exception:
        pass

    # Primary WMI query filtering out static TjMax sensors
    for ns in ("root\\LibreHardwareMonitor", "root\\OpenHardwareMonitor"):
        try:
            hw = wmi.WMI(namespace=ns)
            sensors = hw.query("SELECT Name, Identifier, Value FROM Sensor WHERE SensorType='Temperature'")
            fallback = None
            for s in sensors:
                if s.Value is None:
                    continue
                name = (s.Name or "").lower()
                ident = (s.Identifier or "").lower()
                if "distance" in name or "tjmax" in name:
                    continue
                if "intelcpu" in ident or "amdcpu" in ident or "cpu" in name:
                    if "package" in name or "max" in name:
                        return float(s.Value)
                    if fallback is None:
                        fallback = float(s.Value)
            if fallback is not None:
                return fallback
        except Exception:
            pass

    return 45.0


def main():
    ser = None
    try:
        while True:
            try:
                if ser is None or not ser.is_open:
                    port = find_esp_port()
                    if not port:
                        print("Waiting for ESP32-C3...")
                        time.sleep(2)
                        continue
                    ser = open_serial_no_reset(port)
                    print(f"Connected to {port}")

                temp = get_cpu_temp()
                idle_sec = get_idle_seconds()
                payload = f"T:{temp:.1f},I:{idle_sec}\n"
                ser.write(payload.encode("utf-8"))
                print(f"Sent -> {payload.strip()}")
                time.sleep(1)

            except (serial.SerialException, OSError):
                print("Connection lost. Reconnecting...")
                if ser:
                    ser.close()
                ser = None
                time.sleep(2)
    except KeyboardInterrupt:
        print("\nStopped by user.")
    finally:
        if ser and ser.is_open:
            ser.dtr = False
            ser.rts = False
            ser.close()


if __name__ == "__main__":
    main()