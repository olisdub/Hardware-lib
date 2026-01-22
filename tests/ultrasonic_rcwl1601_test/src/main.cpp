#include <Arduino.h>

#include <sensors/UltrasonicRCWL1601.h>

// =========================
// Pin configuration
// =========================
// Adapt if needed to your wiring
static constexpr uint8_t TRIG_PIN = D2;
static constexpr uint8_t ECHO_PIN = D3;

// =========================
// Sensor instance
// =========================
using Ultrasonic =
    Hardware::Sensors::UltrasonicRCWL1601<TRIG_PIN, ECHO_PIN>;

// threshold = 100 mm
// update interval = 60 ms
// stable delay = 1000 ms
Ultrasonic sensor(100, 60, 1000);

uint32_t last_print_ms = 0;

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("=== Ultrasonic RCWL-1601 test ===");
    Serial.println("Non-blocking FSM based driver");
    Serial.println();

    sensor.begin();

    Serial.println("Sensor initialized.");
    Serial.println("Move an object in front of the sensor...");
    Serial.println();
}

void loop() {
    sensor.update();

    const uint32_t now = millis();

    // Print at a slow rate to keep logs readable
    if (now - last_print_ms >= 100) {
        last_print_ms = now;

        if (sensor.hasNewSample()) {
            Serial.print("distance_mm=");
            Serial.print(sensor.distanceMm());

            Serial.print(" raw=");
            Serial.print(sensor.isRawDetected() ? "1" : "0");

            Serial.print(" stable=");
            Serial.println(sensor.isObjectDetected() ? "1" : "0");
        } else {
            // Uncomment for debugging FSM activity
            // Serial.println("waiting...");
        }
    }

    // Keep loop responsive
    delay(1);
}
