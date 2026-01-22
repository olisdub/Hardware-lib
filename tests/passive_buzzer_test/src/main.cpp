#include <Arduino.h>
#include <audio/PassiveBuzzer.h>

using Hardware::Audio::PassiveBuzzer;

static constexpr uint8_t BUZZER_PIN = D1;

PassiveBuzzer<BUZZER_PIN, 0> buzzer;

unsigned long lastStep = 0;
int step = 0;

void setup() {
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n=== PassiveBuzzer test ===");
    buzzer.begin();
}

void loop() {
    buzzer.update();

    if (millis() - lastStep < 2000) {
        return;
    }
    lastStep = millis();

    switch (step) {
        case 0:
            Serial.println("A4 (440 Hz)");
            buzzer.playTone(440, 500);
            break;

        case 1:
            Serial.println("C5 (523 Hz)");
            buzzer.playTone(523, 500);
            break;

        case 2:
            Serial.println("E5 (659 Hz)");
            buzzer.playTone(659, 500);
            break;

        case 3:
            Serial.println("G4 (392 Hz)");
            buzzer.playTone(392, 500);
            break;
    }

    step = (step + 1) % 4;
}
