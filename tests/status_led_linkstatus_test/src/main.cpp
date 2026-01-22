#include <Arduino.h>

#include <ui/UiIntent.h>
#include <ui/IIndicator.h>

#include <Link/LinkStatus.h>
#include <Link/LinkState.h>

#include <ui/StatusLed.h>
#include <ui/StatusLedIndicator.h>

using CommonUI::Link::LinkState;
using CommonUI::UI::UiIntent;

static constexpr uint8_t STATUS_LED_PIN = D0;

// Hardware
Hardware::UI::StatusLed<STATUS_LED_PIN> statusLed;
Hardware::UI::StatusLedIndicator<STATUS_LED_PIN> indicator(statusLed);

// Link logic
CommonUI::Link::LinkStatus linkStatus(indicator);

unsigned long lastStep = 0;
int step = 0;

void setup() {
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n=== StatusLedIndicator integration test ===");

    statusLed.begin();
}

void loop() {
    constexpr unsigned long STEP_MS = 2000;

    if (millis() - lastStep < STEP_MS) {
        statusLed.update();   // IMPORTANT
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
