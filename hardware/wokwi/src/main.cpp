
#include <Arduino.h>

#define SENSOR_PIN 34
#define FAULT_LED 2
#define FAULT_BUTTON 25

#define SENSOR_MIN 20.0f
#define SENSOR_MAX 80.0f

bool previousButtonState = HIGH;

void setup()
{
    Serial.begin(115200);

    pinMode(FAULT_LED, OUTPUT);
    pinMode(FAULT_BUTTON, INPUT_PULLUP);

    digitalWrite(FAULT_LED, LOW);

    Serial.println("================================");
    Serial.println("FAULT TOLERANT CONTROLLER");
    Serial.println("ESP32 VIRTUAL HARDWARE");
    Serial.println("================================");
}

void loop()
{
    int raw_value = analogRead(SENSOR_PIN);

    float sensor_value =
        (raw_value / 4095.0f) * 100.0f;

    bool fault_detected =
        (sensor_value < SENSOR_MIN ||
         sensor_value > SENSOR_MAX);

    digitalWrite(
        FAULT_LED,
        fault_detected ? HIGH : LOW
    );

    Serial.println(
        fault_detected
            ? "FAULT DETECTED!"
            : "SENSOR STATUS: NORMAL"
    );

    Serial.print("Raw ADC: ");
    Serial.println(raw_value);

    Serial.print("Sensor Value: ");
    Serial.print(sensor_value);
    Serial.println("%");

    bool currentButtonState =
        digitalRead(FAULT_BUTTON);

    if (previousButtonState == HIGH &&
        currentButtonState == LOW)
    {
        Serial.println("PRIMARY_FAILURE_COMMAND");
        Serial.println("[ESP32] Primary failure button pressed.");
    }

    previousButtonState = currentButtonState;

    Serial.println("----------------------------");

    delay(200);
}
