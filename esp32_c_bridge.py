
import re
import subprocess
from pathlib import Path

import serial

BASE_DIR = Path(__file__).resolve().parent
C_EXECUTABLE = BASE_DIR / "build" / "live_controller.exe"

SERIAL_PORT = "rfc2217://localhost:4000"
BAUD_RATE = 115200

SENSOR_PATTERN = re.compile(
    r"Sensor Value:\s*([0-9]+(?:\.[0-9]+)?)%"
)

FAILURE_COMMAND = "PRIMARY_FAILURE_COMMAND"


def main():
    if not C_EXECUTABLE.exists():
        print("ERROR: Live C controller executable not found.")
        return

    esp32 = None
    controller = None

    try:
        print("Connecting to Wokwi ESP32...")

        esp32 = serial.serial_for_url(
            SERIAL_PORT,
            baudrate=BAUD_RATE,
            timeout=2
        )

        print("ESP32 serial connection established.")

        controller = subprocess.Popen(
            [str(C_EXECUTABLE)],
            cwd=str(BASE_DIR),
            stdin=subprocess.PIPE,
            text=True,
            bufsize=1
        )

        print("C controller started.")
        print("Waiting for sensor readings and fault commands.")
        print("Press Ctrl+C to stop.\n")

        while True:
            raw_line = esp32.readline()

            if not raw_line:
                continue

            line = raw_line.decode(
                "utf-8",
                errors="replace"
            ).strip()

            if FAILURE_COMMAND in line:
                print("\n[BRIDGE] Primary failure command received.")

                if controller.poll() is not None:
                    print("ERROR: C controller has stopped.")
                    break

                controller.stdin.write(
                    FAILURE_COMMAND + "\n"
                )
                controller.stdin.flush()

                continue

            match = SENSOR_PATTERN.search(line)

            if match:
                sensor_value = float(match.group(1))

                print(
                    f"[BRIDGE] ESP32 sensor value: "
                    f"{sensor_value:.2f}%"
                )

                if controller.poll() is not None:
                    print("ERROR: C controller has stopped.")
                    break

                controller.stdin.write(
                    f"{sensor_value:.2f}\n"
                )
                controller.stdin.flush()

    except KeyboardInterrupt:
        print("\nStopping serial bridge...")

    except Exception as error:
        print("Bridge error:", error)

    finally:
        if esp32 is not None:
            esp32.close()

        if controller is not None:
            if controller.poll() is None:
                controller.stdin.close()
                controller.wait(timeout=5)

        print("Serial bridge stopped.")


if __name__ == "__main__":
    main()
