#pragma once

#include <Arduino.h>

namespace Hardware::Audio {

/**
 * @class PassiveBuzzer
 * @brief Non-blocking driver for a passive buzzer using PWM (LEDC).
 *
 * This class provides a low-level driver for controlling a passive buzzer
 * by generating square waves at specific frequencies using the ESP32 LEDC
 * hardware PWM peripheral.
 *
 * Responsibilities:
 * - Configure a GPIO pin for PWM output.
 * - Generate a tone at a given frequency.
 * - Stop the tone automatically after a specified duration.
 * - Operate in a fully non-blocking manner using update().
 *
 * Design notes:
 * - This driver plays a single tone at a time.
 * - Sequencing or melodies must be handled by higher-level components.
 * - The LEDC channel is specified at compile time to avoid runtime conflicts.
 *
 * Typical usage:
 * @code
 * PassiveBuzzer<D1, 0> buzzer;
 *
 * void setup() {
 *     buzzer.begin();
 *     buzzer.playTone(440, 500); // A4 for 500 ms
 * }
 *
 * void loop() {
 *     buzzer.update();
 * }
 * @endcode
 *
 * @tparam PIN     GPIO pin connected to the passive buzzer.
 * @tparam CHANNEL LEDC channel used for PWM generation.
 */
template<uint8_t PIN, uint8_t CHANNEL = 0>
class PassiveBuzzer {
public:
    /**
     * @brief Initialize the PWM channel and attach it to the buzzer pin.
     *
     * Must be called once during system initialization.
     */
    void begin() {
        ledcSetup(CHANNEL, 1000, 8);   // default setup, frequency overridden later
        ledcAttachPin(PIN, CHANNEL);
        stop();
    }

    /**
     * @brief Play a tone at a given frequency for a specified duration.
     *
     * @param frequency Frequency in Hertz.
     * @param durationMs Duration in milliseconds.
     */
    void playTone(uint16_t frequency, uint16_t durationMs) {
        ledcWriteTone(CHANNEL, frequency);
        active_ = true;
        endTimeMs_ = millis() + durationMs;
    }

    /**
     * @brief Stop any currently playing tone immediately.
     */
    void stop() {
        ledcWrite(CHANNEL, 0);
        active_ = false;
    }

    /**
     * @brief Update the buzzer state.
     *
     * This method must be called regularly from the main loop.
     * It stops the tone automatically once the duration has elapsed.
     */
    void update() {
        if (!active_) return;

        if (millis() >= endTimeMs_) {
            stop();
        }
    }

private:
    bool active_ = false;
    unsigned long endTimeMs_ = 0;
};

} // namespace Hardware::Audio
