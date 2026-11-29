import serial
import time

print("Connecting to Wokwi ESP32...")

try:
    esp32 = serial.serial_for_url(
        "rfc2217://localhost:4000",
        baudrate=115200,
        timeout=2
    )

    print("Connected successfully!")
    print("Waiting for ESP32 sensor readings...\n")

    start_time = time.time()

    while time.time() - start_time < 20:
        line = esp32.readline()

        if line:
            print(line.decode("utf-8", errors="replace").strip())

    esp32.close()
    print("\nSerial test completed.")

except Exception as error:
    print("Serial connection error:", error)
