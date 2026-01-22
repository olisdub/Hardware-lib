#include <Arduino.h>
#include <inputs/Button.h>

using Hardware::Inputs::Button;

// =========================
// Configuration matérielle
// =========================
// Bouton utilisateur connecté sur D1
// (XIAO ESP32-C3 : D1 = GPIO 3)
static constexpr uint8_t USER_BUTTON_PIN = D1;

// =========================
// Bouton utilisateur
// =========================
// Mode RISING_EDGE :
// - l’intention est validée dès que l’appui est détecté
// - le maintien ou le relâchement n’ont aucun effet
Button userButton(
    USER_BUTTON_PIN,
    Button::Wiring::NO,
    Button::TriggerMode::RISING_EDGE
);

// =========================
// Setup
// =========================
void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("=== USER BUTTON TEST ===");
    Serial.println("Pin         : D1 (GPIO 3)");
    Serial.println("Mode        : RISING_EDGE");
    Serial.println("Utilisateur : bouton large / accessibilité");
    Serial.println("Action      : appuyer (une fois suffit)");
    Serial.println();

    userButton.begin();
}

// =========================
// Loop
// =========================
void loop() {
    userButton.update();

    if (userButton.wasShortPressed()) {
        Serial.println("[USER] INTENTION DETECTEE (appui valide)");
    }
}
