#include <Arduino.h>

// ---------- CommonUI ----------
#include <ui/UiIntent.h>
#include <ui/IIndicator.h>
#include <ui/CompositeIndicator.h>

#include <Link/LinkStatus.h>
#include <Link/LinkState.h>

// ---------- Hardware ----------
#include <ui/StatusLed.h>
#include <ui/StatusLedIndicator.h>

#include <audio/Buzzer.h>
#include <audio/BuzzerIndicator.h>

using CommonUI::Link::LinkState;

// -------------------- Pins --------------------
static constexpr uint8_t STATUS_LED_PIN = D0;
static constexpr uint8_t BUZZER_PIN     = D2;

// -------------------- Hardware ----------------
Hardware::UI::StatusLed<STATUS_LED_PIN> statusLed;
Hardware::Audio::Buzzer<BUZZER_PIN> buzzer;

Hardware::UI::StatusLedIndicator<STATUS_LED_PIN> ledIndicator(statusLed);
Hardware::Audio::BuzzerIndicator<BUZZER_PIN>     buzzerIndicator(buzzer);

// -------------------- Composite ----------------
CommonUI::UI::CompositeIndicator compositeIndicator(
    ledIndicator,
    buzzerIndicator
);

// -------------------- Link logic ----------------
CommonUI::Link::LinkStatus linkStatus(compositeIndicator);

// -------------------- Test loop ----------------
unsigned long lastStep = 0;
int step = 0;

void setup() {
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n=== CompositeIndicator (LED + Buzzer) test ===");

    statusLed.begin();
    buzzer.begin();
}

void loop() {
    constexpr unsigned long STEP_MS = 3000;

    statusLed.update();
    buzzer.update();

    if (millis() - lastStep < STEP_MS) {
        return;
    }
    lastStep = millis();

    switch (step) {
        case 0:
            Serial.println("Booting / Activity");
            linkStatus.update(LinkState::Booting);
            break;

        case 1:
            Serial.println("Searching / Activity");
            linkStatus.update(LinkState::Searching);
            break;

        case 2:
            Serial.println("Connecting / Activity");
            linkStatus.update(LinkState::Connecting);
            break;

        case 3:
            Serial.println("Connected / On");
            linkStatus.update(LinkState::Connected);
            break;

        case 4:
            Serial.println("Disconnected / Warning");
            linkStatus.update(LinkState::Disconnected);
            break;

        case 5:
            Serial.println("Error / Error");
            linkStatus.update(LinkState::Error);
            break;
    }

    step = (step + 1) % 6;
}
