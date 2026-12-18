
#!/usr/bin/env bash
set -euo pipefail

# Locate the repository dir
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
INSTALL_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd -P)"

TELEMETRY_DIR="$INSTALL_DIR/pc-telemetry"
SERVICE_TEMPLATE="$INSTALL_DIR/systemd/cody-telemetry.service.in"
SERVICE_DIR="$HOME/.config/systemd/user"
SERVICE_FILE="$SERVICE_DIR/cody-telemetry.service"

echo "Installing Cody Linux telemetry..."
echo "Project directory: $INSTALL_DIR"
echo

# Check required files exist
if [[ ! -f "$TELEMETRY_DIR/telemetry.py" ]]; then
    echo "Error: telemetry.py not found."
    exit 1
fi

if [[ ! -f "$TELEMETRY_DIR/requirements.txt" ]]; then
    echo "Error: requirements.txt not found."
    exit 1
fi

if [[ ! -f "$SERVICE_TEMPLATE" ]]; then
    echo "Error: systemd service template not found."
    exit 1
fi

# Check system dependencies
for command in python3 systemctl swayidle; do
    if ! command -v "$command" >/dev/null 2>&1; then
        echo "Error: Required command '$command' was not found."
        exit 1
    fi
done

# Create Python virtual environment
if [[ ! -x "$TELEMETRY_DIR/.venv/bin/python" ]]; then
    echo "Creating Python virtual environment..."
    python3 -m venv "$TELEMETRY_DIR/.venv"
fi

# Install Python dependencies
echo "Installing Python dependencies..."
"$TELEMETRY_DIR/.venv/bin/python" -m pip install \
    -r "$TELEMETRY_DIR/requirements.txt"

# Generate systemd service
echo "Generating systemd service..."

mkdir -p "$SERVICE_DIR"

python3 - "$SERVICE_TEMPLATE" "$SERVICE_FILE" "$INSTALL_DIR" <<'PYTHON'
import pathlib
import sys

template = pathlib.Path(sys.argv[1]).read_text()
service_path = pathlib.Path(sys.argv[2])
install_dir = sys.argv[3]

service = template.replace("@INSTALL_DIR@", install_dir)
service_path.write_text(service)
PYTHON

# Register and enable the service.
echo "Registering systemd service..."

systemctl --user daemon-reload
systemctl --user enable --now cody-telemetry.service

echo
echo "Cody telemetry installed successfully!"
echo "Service status:"
systemctl --user --no-pager status cody-telemetry.service
