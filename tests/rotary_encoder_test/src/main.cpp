#include <Arduino.h>

#include <inputs/RotaryEncoderKY040.h>

// ─────────────────────────────────────────────
// Pin mapping (XIAO ESP32-C3)
// ─────────────────────────────────────────────
// Adapt if needed
static constexpr uint8_t PIN_CLK = D2; // GPIO4
static constexpr uint8_t PIN_DT  = D3; // GPIO5
static constexpr uint8_t PIN_SW  = D9; // GPIO9

using Encoder = RotaryEncoderKY040<PIN_CLK, PIN_DT, PIN_SW>;
Encoder encoder;

// ─────────────────────────────────────────────
// Logical volume value (test purpose only)
// ─────────────────────────────────────────────
float volume = 0.5f;          // 0.0 .. 1.0
static constexpr float STEP = 0.05f;

// ─────────────────────────────────────────────
// Timing
// ─────────────────────────────────────────────
static constexpr uint32_t LOG_PERIOD_MS = 2000;
uint32_t lastLogMs = 0;

// ─────────────────────────────────────────────
// Setup
// ─────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("[ENC TEST] KY-040 rotary encoder test");
  Serial.print("[ENC TEST] Pins: CLK=");
  Serial.print(PIN_CLK);
  Serial.print(" DT=");
  Serial.print(PIN_DT);
  Serial.print(" SW=");
  Serial.println(PIN_SW);

  encoder.begin();

  Serial.println("[ENC TEST] Ready. Rotate encoder or press button.");
}

// ─────────────────────────────────────────────
// Loop
// ─────────────────────────────────────────────
void loop() {
  // Read rotation
  int8_t delta = encoder.readDelta();
  if (delta != 0) {
    volume += delta * STEP;
    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;

    Serial.print("[ENC TEST] Rotation ");
    Serial.print(delta > 0 ? "+" : "-");
    Serial.print(" → volume=");
    Serial.println(volume, 2);
  }

  // Read button
  if (encoder.buttonPressed()) {
    Serial.println("[ENC TEST] Button pressed");
  }

  // Periodic heartbeat
  uint32_t now = millis();
  if (now - lastLogMs >= LOG_PERIOD_MS) {
    lastLogMs = now;
    Serial.print("[ENC TEST] Alive | volume=");
    Serial.println(volume, 2);
  }

  delay(5); // debounce-friendly, non blocking
}
