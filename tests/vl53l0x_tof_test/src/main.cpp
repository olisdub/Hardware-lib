#include <Arduino.h>

#include <sensors/ToFSensorVL53L0X.h>

// Seeed XIAO ESP32-C3 default I2C pins (commonly used):
// SDA = D4, SCL = D5
static constexpr uint8_t I2C_SDA_PIN = D4;
static constexpr uint8_t I2C_SCL_PIN = D5;

using ToF = Hardware::Sensors::ToFSensorVL53L0X<I2C_SDA_PIN, I2C_SCL_PIN>;

ToF tof(/*threshold_mm=*/80, /*interval_ms=*/25, /*stableDelay_ms=*/1000, /*continuous_period_ms=*/50);

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("=== VL53L0X ToF test (Hardware-lib) ===");

    if (!tof.begin()) {
        Serial.print("ToF begin() failed, status=");
        Serial.println(static_cast<int>(tof.status()));
    } else {
        Serial.println("ToF initialized.");
    }
}

void loop() {
    tof.update();

    if (tof.hasNewSample()) {
        Serial.print("distance_mm=");
        Serial.print(tof.distanceMm());
        Serial.print(" raw=");
        Serial.print(tof.isRawDetected() ? "1" : "0");
        Serial.print(" stable=");
        Serial.println(tof.isObjectDetected() ? "1" : "0");
    }

    // Keep the loop responsive.
    delay(1);
}
