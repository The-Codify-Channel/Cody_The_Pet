from pathlib import Path


HWMON_PATH = Path("/sys/class/hwmon")


def get_cpu_temp():
    for device in HWMON_PATH.glob("hwmon*"):
        try:
            name = (device / "name").read_text().strip()

            if name == "k10temp":
                target_label = "Tctl"
            elif name == "coretemp":
                target_label = "Package id"
            else:
                continue

            for label_file in device.glob("temp*_label"):
                label = label_file.read_text().strip()

                if label.startswith(target_label):
                    input_file = label_file.with_name(
                        label_file.name.replace("_label", "_input")
                    )

                    temperature = int(input_file.read_text().strip())
                    return temperature / 1000.0

        except (OSError, ValueError):
            continue

    raise RuntimeError("No supported CPU temperature sensor found")


if __name__ == "__main__":
    print(f"CPU temperature: {get_cpu_temp():.1f}°C")
