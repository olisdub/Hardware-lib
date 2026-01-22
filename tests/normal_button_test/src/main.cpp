#include <Arduino.h>
#include <inputs/Button.h>

using Hardware::Inputs::Button;

// =========================
// Configuration matérielle
// =========================
// Bouton normal connecté sur D1
// (XIAO ESP32-C3 : D1 = GPIO 3)
static constexpr uint8_t NORMAL_BUTTON_PIN = D1;

// =========================
// Bouton normal
// =========================
// Mode LEVEL :
// - SHORT
// - DOUBLE_CLICK
// - LONG
// - VERY_LONG
Button normalButton(
    NORMAL_BUTTON_PIN,
    Button::Wiring::NO,
    Button::TriggerMode::LEVEL
);

// =========================
// Setup
// =========================
void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("=== NORMAL BUTTON TEST ===");
    Serial.println("Pin         : D1 (GPIO 3)");
    Serial.println("Mode        : LEVEL");
    Serial.println("Actions :");
    Serial.println(" - SHORT        : appui bref");
    Serial.println(" - DOUBLE_CLICK : deux appuis rapides");
    Serial.println(" - LONG         : >= 800 ms");
    Serial.println(" - VERY_LONG    : >= 3000 ms");
    Serial.println();

    normalButton.begin();
}

// =========================
// Loop
// =========================
void loop() {
    normalButton.update();

    if (normalButton.wasShortPressed()) {
        Serial.println("[NORMAL] SHORT");
    }

    if (normalButton.wasDoubleClicked()) {
        Serial.println("[NORMAL] DOUBLE CLICK");
    }

    if (normalButton.wasLongPressed()) {
        Serial.println("[NORMAL] LONG");
    }

    if (normalButton.wasVeryLongPressed()) {
        Serial.println("[NORMAL] VERY LONG");
    }
}
