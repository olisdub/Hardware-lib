#pragma once

#include <FastLED.h>

#include <ui/IIndicator.h>
#include "StatusLed.h"

namespace Hardware::UI {

/**
 * @class StatusLedIndicator
 * @brief Adapter between CommonUI UiIntent and a physical StatusLed.
 *
 * This class implements the CommonUI::UI::IIndicator interface and translates
 * high-level, hardware-agnostic UI intentions (UiIntent) into concrete LED
 * patterns handled by StatusLed.
 *
 * Responsibilities:
 * - Receive UiIntent from CommonUI (e.g. LinkStatus).
 * - Map each intent to a visual LED pattern (color, animation, timing).
 * - Delegate all low-level LED handling to StatusLed.
 *
 * Design notes:
 * - This class is hardware-specific and belongs to Hardware::UI.
 * - It intentionally contains FastLED concepts (CRGB, patterns).
 * - StatusLed itself is not modified and remains reusable on its own.
 * - The LED data pin is enforced at compile time via a template parameter.
 *
 * Typical usage:
 * @code
 * static constexpr uint8_t STATUS_LED_PIN = D0;
 *
 * StatusLed<STATUS_LED_PIN> led;
 * StatusLedIndicator<STATUS_LED_PIN> indicator(led);
 *
 * LinkStatus linkStatus(indicator);
 * @endcode
 *
 * @tparam DATA_PIN GPIO pin connected to the LED data line.
 */
template<uint8_t DATA_PIN>
class StatusLedIndicator : public CommonUI::UI::IIndicator {
public:
    /**
     * @brief Construct a StatusLedIndicator.
     *
     * @param led Reference to an already instantiated StatusLed.
     *            The lifetime of the StatusLed must exceed that of this adapter.
     */
    explicit StatusLedIndicator(StatusLed<DATA_PIN>& led)
        : led_(led) {}

    /**
     * @brief Apply a UI intent to the status LED.
     *
     * This method translates a high-level UiIntent into a concrete LED style
     * (pattern, colors, timing) and applies it to the underlying StatusLed.
     *
     * The call is non-blocking; animation timing is handled by StatusLed::update().
     *
     * @param intent The UI intention to render visually.
     */
    void set(CommonUI::UI::UiIntent intent) override {
        switch (intent) {
            case CommonUI::UI::UiIntent::Off:
                led_.setStyle({
                    LedPattern::OFF,
                    CRGB::Black,
                    CRGB::Black,
                    0, 0
                });
                break;

            case CommonUI::UI::UiIntent::Activity:
                // System is active (booting, scanning, connecting, waiting)
                led_.setStyle({
                    LedPattern::PULSE,
                    CRGB::Blue,
                    CRGB::Black,
                    0, 0
                });
                break;

            case CommonUI::UI::UiIntent::On:
                // Stable and operational state
                led_.setStyle({
                    LedPattern::SOLID,
                    CRGB::Green,
                    CRGB::Black,
                    0, 0
                });
                break;

            case CommonUI::UI::UiIntent::Warning:
                // Non-fatal issue (disconnected, degraded state)
                led_.setStyle({
                    LedPattern::BLINK,
                    CRGB::Orange,
                    CRGB::Black,
                    300, 300
                });
                break;

            case CommonUI::UI::UiIntent::Error:
                // Critical error state
                led_.setStyle({
                    LedPattern::ALTERNATE,
                    CRGB::Red,
                    CRGB::Blue,
                    250, 250
                });
                break;
        }
    }

private:
    /**
     * @brief Reference to the underlying hardware LED driver.
     *
     * StatusLed owns the actual LED buffer, timing and FastLED interaction.
     * This adapter never accesses the LED hardware directly.
     */
    StatusLed<DATA_PIN>& led_;
};

} // namespace Hardware::UI
