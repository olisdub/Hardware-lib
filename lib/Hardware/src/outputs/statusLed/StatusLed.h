#pragma once

#include <Arduino.h>
#include <FastLED.h>

namespace Hardware {
namespace UI {

/**
 * @enum LedPattern
 * @brief Supported LED behavior patterns.
 *
 * These patterns describe *how* the LED behaves over time.
 * They are purely visual and contain no business or communication logic.
 */
enum class LedPattern {
    OFF,        ///< LED is turned off
    SOLID,      ///< LED is continuously on with a single color
    BLINK,      ///< LED blinks on/off with configurable timing
    PULSE,      ///< LED smoothly pulses using a sine-based brightness curve
    ALTERNATE   ///< LED alternates between two colors
};

/**
 * @struct LedStyle
 * @brief Visual style definition for a StatusLed.
 *
 * A LedStyle fully describes how the LED should behave:
 * - pattern type
 * - one or two colors
 * - timing parameters (if applicable)
 *
 * Interpretation of fields depends on the selected LedPattern.
 */
struct LedStyle {
    LedPattern pattern; ///< Behavior pattern
    CRGB color1;        ///< Primary color
    CRGB color2;        ///< Secondary color (used for ALTERNATE)
    uint16_t onMs;      ///< ON duration in milliseconds (BLINK / ALTERNATE)
    uint16_t offMs;     ///< OFF duration in milliseconds (BLINK)
};

/**
 * @class StatusLed
 * @brief Single RGB status LED driven by FastLED.
 *
 * This class implements a **hardware-level user interface indicator**
 * based on a single RGB LED (e.g. WS2811 / WS2812).
 *
 * Design goals:
 * - Non-blocking operation
 * - Deterministic timing
 * - No dependency on BLE or higher-level logic
 * - FastLED-compatible implementation
 *
 * @tparam DATA_PIN Arduino pin connected to the LED data line.
 *
 * @note
 * The DATA_PIN is a compile-time template parameter.
 * This is required by FastLED and ensures optimal performance
 * on ESP32 and similar platforms.
 */
template<uint8_t DATA_PIN>
class StatusLed {
public:
    /**
     * @brief Initialize the LED hardware.
     *
     * This method must be called once during setup().
     */
    void begin() {
        FastLED.addLeds<WS2811, DATA_PIN, GRB>(leds_, NUM_LEDS);
        FastLED.clear();
        FastLED.show();
        lastUpdate_ = millis();
    }

    /**
     * @brief Apply a new visual style to the LED.
     *
     * Changing the style resets the internal timing state.
     *
     * @param style New LED style to apply.
     */
    void setStyle(const LedStyle& style) {
        current_ = style;
        lastUpdate_ = millis();
        ledOn_ = false;
    }

    /**
     * @brief Update the LED state.
     *
     * This method must be called regularly from the main loop.
     * It is non-blocking and handles timing internally.
     */
    void update() {
        uint32_t now = millis();

        switch (current_.pattern) {

            case LedPattern::OFF:
                setColor(CRGB::Black);
                break;

            case LedPattern::SOLID:
                setColor(current_.color1);
                break;

            case LedPattern::BLINK:
                if (now - lastUpdate_ >= (ledOn_ ? current_.onMs : current_.offMs)) {
                    ledOn_ = !ledOn_;
                    lastUpdate_ = now;
                    setColor(ledOn_ ? current_.color1 : CRGB::Black);
                }
                break;

            case LedPattern::ALTERNATE:
                if (now - lastUpdate_ >= current_.onMs) {
                    ledOn_ = !ledOn_;
                    lastUpdate_ = now;
                    setColor(ledOn_ ? current_.color1 : current_.color2);
                }
                break;

            case LedPattern::PULSE: {
                uint8_t brightness = beatsin8(20, 30, 255);
                CRGB c = current_.color1;
                c.nscale8(brightness);
                setColor(c);
                break;
            }
        }
    }

private:
    static constexpr uint8_t NUM_LEDS = 1; ///< Single LED instance

    CRGB leds_[NUM_LEDS];          ///< FastLED pixel buffer
    LedStyle current_ {            ///< Current visual style
        LedPattern::OFF,
        CRGB::Black,
        CRGB::Black,
        0,
        0
    };

    uint32_t lastUpdate_ {0};      ///< Last timing reference (ms)
    bool ledOn_ {false};           ///< Current ON/OFF state

    /**
     * @brief Set the LED color immediately.
     *
     * @param color RGB color to apply.
     */
    void setColor(const CRGB& color) {
        leds_[0] = color;
        FastLED.show();
    }
};

} // namespace UI
} // namespace Hardware
