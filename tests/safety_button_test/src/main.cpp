#include <Arduino.h>
#include <inputs/SafetyButton.h>

using Hardware::Inputs::SafetyButton;
using Hardware::Inputs::Button;

// =========================
// Configuration matérielle
// =========================
// Bouton safety connecté sur D1
// (XIAO ESP32-C3 : D1 = GPIO 3)
static constexpr uint8_t SAFETY_BUTTON_PIN = D1;

// =========================
// Bouton safety (aidant)
// =========================
// - jamais désactivable
// - responsabilité sécurité
// - VERY_LONG utilisé comme safety cut
SafetyButton safetyButton(
    SAFETY_BUTTON_PIN,
    Button::Wiring::NO
);

// =========================
// Callback sécurité
// =========================
void onSafetyEvent(Button::Event event) {
    switch (event) {
        case Button::Event::VERY_LONG:
            Serial.println("!!! SAFETY CUT TRIGGERED (VERY_LONG) !!!");
            break;

        case Button::Event::LONG:
            Serial.println("[SAFETY] LONG press");
            break;

        case Button::Event::SHORT:
            Serial.println("[SAFETY] SHORT press");
            break;

        default:
            break;
    }
}

// =========================
// Setup
// =========================
void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("=== SAFETY BUTTON TEST ===");
    Serial.println("Pin         : D1 (GPIO 3)");
    Serial.println("Role        : Aidant / Sécurité");
    Serial.println("Actions :");
    Serial.println(" - SHORT      : appui bref");
    Serial.println(" - LONG       : >= 800 ms");
    Serial.println(" - VERY_LONG  : >= 3000 ms (SAFETY CUT)");
    Serial.println();

    safetyButton.begin();

    // 🔔 Enregistrement de la callback
    safetyButton.onEvent(onSafetyEvent);
}

// =========================
// Loop
// =========================
void loop() {
    // La callback gère les événements
    safetyButton.update();
}
