
import shutil
import subprocess
import threading


class IdleMonitor:
    def __init__(self, threshold=120):
        self.threshold = threshold
        self._idle = threading.Event()
        self._process = None
        self._reader = None

    def start(self):
        swayidle = shutil.which("swayidle")

        if not swayidle:
            raise RuntimeError("swayidle is not installed")

        self._process = subprocess.Popen(
            [
                swayidle,
                "timeout", str(self.threshold),
                'printf "IDLE\\n"',
                "resume",
                'printf "ACTIVE\\n"',
            ],
            stdout=subprocess.PIPE,
            text=True,
            bufsize=1,
        )

        self._reader = threading.Thread(
            target=self._read_events,
            daemon=True,
        )
        self._reader.start()

    def _read_events(self):
        try:
            for line in self._process.stdout:
                event = line.strip()

                if event == "IDLE":
                    self._idle.set()
                elif event == "ACTIVE":
                    self._idle.clear()
        finally:
            self._idle.clear()

    def get_idle_seconds(self):
        return self.threshold if self._idle.is_set() else 0

    def is_running(self):
        return (
            self._process is not None
            and self._process.poll() is None
        )

    def stop(self):
        if self._process and self._process.poll() is None:
            self._process.terminate()
            self._process.wait(timeout=2)
