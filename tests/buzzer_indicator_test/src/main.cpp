#include <Arduino.h>

#include <ui/UiIntent.h>

#include <audio/Buzzer.h>
#include <audio/BuzzerIndicator.h>

using CommonUI::UI::UiIntent;

static constexpr uint8_t BUZZER_PIN = D2;

Hardware::Audio::Buzzer<BUZZER_PIN> buzzer;
Hardware::Audio::BuzzerIndicator<BUZZER_PIN> indicator(buzzer);

unsigned long lastStep = 0;
int step = 0;

void setup() {
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n=== BuzzerIndicator test ===");
    buzzer.begin();
}

void loop() {
    constexpr unsigned long STEP_MS = 3000;

    buzzer.update();

    if (millis() - lastStep < STEP_MS) {
        return;
    }
    lastStep = millis();

    switch (step) {
        case 0:
            Serial.println("Activity");
            indicator.set(UiIntent::Activity);
            break;
        case 1:
            Serial.println("On");
            indicator.set(UiIntent::On);
            break;
        case 2:
            Serial.println("Warning");
            indicator.set(UiIntent::Warning);
            break;
        case 3:
            Serial.println("Error");
            indicator.set(UiIntent::Error);
            break;
        case 4:
            Serial.println("Off");
            indicator.set(UiIntent::Off);
            break;
    }

    step = (step + 1) % 5;
}
