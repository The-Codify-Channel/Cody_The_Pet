
import time
import serial
import serial.tools.list_ports
from cpu_temp import get_cpu_temp
from idle_state import IdleMonitor


BAUD_RATE = 115200
ESPRESSIF_VID = 0x303A
IDLE_THRESHOLD = 120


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
    ser.open()
    return ser


def main():
    ser = None
    idle_monitor = IdleMonitor(threshold=IDLE_THRESHOLD)

    try:
        idle_monitor.start()
        print("Idle monitor started.")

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
                idle_sec = idle_monitor.get_idle_seconds()
                payload = f"T:{temp:.1f},I:{idle_sec}\n"
                sent = ser.write(payload.encode("utf-8"))

                time.sleep(1)

            except (serial.SerialException, OSError) as e:
                print("Connection lost. Reconnecting...")
                if ser:
                    ser.close()
                ser = None
                time.sleep(2)
    except KeyboardInterrupt:
        print("\nStopped by user.")
    finally:
        if ser and ser.is_open:
            ser.close()
        idle_monitor.stop()
        print("Telemetry stopped.")


if __name__ == "__main__":
    main()
