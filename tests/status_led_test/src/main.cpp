#include <Arduino.h>
#include <ui/StatusLed.h>

using Hardware::UI::StatusLed;
using Hardware::UI::LedPattern;
using Hardware::UI::LedStyle;

static constexpr uint8_t STATUS_LED_PIN = D0;

// Template instantiation
StatusLed<STATUS_LED_PIN> statusLed;

void setup() {
    Serial.begin(115200);
    delay(500);

    statusLed.begin();

    statusLed.setStyle({
        LedPattern::BLINK,
        CRGB::Green,
        CRGB::Black,
        500,
        500
    });
}

void loop() {
    statusLed.update();
}
