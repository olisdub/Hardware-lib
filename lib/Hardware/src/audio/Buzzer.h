#pragma once

#include <Arduino.h>

namespace Hardware::Audio {

/**
 * @class Buzzer
 * @brief Simple non-blocking buzzer driver using ON/OFF patterns.
 *
 * This class provides a minimal, non-blocking driver for an active buzzer.
 * It generates audible feedback by toggling a GPIO pin according to
 * configurable ON/OFF durations.
 *
 * Responsibilities:
 * - Configure and control a GPIO connected to an active buzzer.
 * - Generate simple beep patterns (periodic or continuous).
 * - Remain fully non-blocking: timing is handled via update().
 *
 * Design notes:
 * - This class assumes an **active buzzer** (internal oscillator).
 * - The buzzer is controlled using digital HIGH/LOW only (no PWM).
 * - Timing is based on millis(), making it suitable for cooperative multitasking.
 * - The GPIO pin is fixed at compile time via a template parameter.
 *
 * This class is a low-level hardware driver and contains no UI or semantic logic.
 * Higher-level mappings (e.g. UiIntent → beep patterns) must be implemented
 * in adapter classes such as BuzzerIndicator.
 *
 * Typical usage:
 * @code
 * static constexpr uint8_t BUZZER_PIN = D1;
 *
 * Buzzer<BUZZER_PIN> buzzer;
 *
 * void setup() {
 *     buzzer.begin();
 * }
 *
 * void loop() {
 *     buzzer.update();
 * }
 * @endcode
 *
 * @tparam PIN GPIO pin connected to the buzzer control input.
 */
template<uint8_t PIN>
class Buzzer {
public:
    /**
     * @brief Initialize the buzzer GPIO.
     *
     * Configures the GPIO as an output and ensures the buzzer is silent.
     * This method must be called once during system initialization.
     */
    void begin() {
        pinMode(PIN, OUTPUT);
        digitalWrite(PIN, LOW);
        lastToggleMs_ = millis();
        active_ = false;
        state_ = false;
    }

    /**
     * @brief Stop any ongoing beep pattern and silence the buzzer.
     *
     * This immediately disables pattern generation and forces the output LOW.
     */
    void off() {
        active_ = false;
        digitalWrite(PIN, LOW);
    }

    /**
     * @brief Start a periodic beep pattern.
     *
     * The buzzer will alternate between ON and OFF states using the specified
     * durations. The pattern runs until off() is called or another beep()
     * invocation replaces it.
     *
     * @param onMs  Duration in milliseconds during which the buzzer is ON.
     * @param offMs Duration in milliseconds during which the buzzer is OFF.
     *              If set to 0, the buzzer will remain continuously ON.
     */
    void beep(uint16_t onMs, uint16_t offMs) {
        onMs_ = onMs;
        offMs_ = offMs;
        active_ = true;
        lastToggleMs_ = millis();
        state_ = true;
        digitalWrite(PIN, HIGH);
    }

    /**
     * @brief Update the buzzer state.
     *
     * This method must be called regularly (typically in the main loop).
     * It updates the buzzer output according to the configured ON/OFF pattern.
     *
     * The method is non-blocking and returns immediately.
     */
    void update() {
        if (!active_) return;

        unsigned long now = millis();
        unsigned long interval = state_ ? onMs_ : offMs_;

        if (now - lastToggleMs_ >= interval) {
            state_ = !state_;
            digitalWrite(PIN, state_ ? HIGH : LOW);
            lastToggleMs_ = now;
        }
    }

private:
    /** Indicates whether a beep pattern is currently active. */
    bool active_ = false;

    /** Current output state: true = ON (HIGH), false = OFF (LOW). */
    bool state_ = false;

    /** Duration of the ON phase in milliseconds. */
    uint16_t onMs_ = 0;

    /** Duration of the OFF phase in milliseconds. */
    uint16_t offMs_ = 0;

    /** Timestamp of the last state change (millis). */
    unsigned long lastToggleMs_ = 0;
};

} // namespace Hardware::Audio
