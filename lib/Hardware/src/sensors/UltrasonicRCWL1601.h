#pragma once

#include <Arduino.h>

namespace Hardware::Sensors {

/**
 * @brief Non-blocking ultrasonic distance sensor driver for RCWL-1601.
 *
 * Electrical characteristics:
 * - VCC: 3.3 V compatible (ESP32-safe)
 * - TRIG: GPIO output
 * - ECHO: GPIO input (3.3 V logic level)
 *
 * Design goals:
 * - Fully non-blocking (FSM-based)
 * - Compile-time pin configuration
 * - No dynamic allocation
 * - No Serial / logging
 *
 * @tparam TRIG_PIN GPIO used to trigger the ultrasonic burst
 * @tparam ECHO_PIN GPIO used to measure the echo pulse width
 */
template<uint8_t TRIG_PIN, uint8_t ECHO_PIN>
class UltrasonicRCWL1601 {
public:
    /**
     * @brief Internal FSM states.
     */
    enum class State : uint8_t {
        Idle,
        TriggerPulse,
        WaitEchoRise,
        WaitEchoFall,
        Compute
    };

    /**
     * @brief Constructor.
     *
     * @param threshold_mm Distance threshold for raw detection.
     * @param update_interval_ms Minimum delay between measurements.
     * @param stable_delay_ms Duration required for stable detection.
     * @param echo_timeout_us Maximum allowed echo pulse duration.
     */
    explicit UltrasonicRCWL1601(
        uint16_t threshold_mm = 100,
        uint32_t update_interval_ms = 60,
        uint32_t stable_delay_ms = 2000,
        uint32_t echo_timeout_us = 30000)
        : threshold_mm_(threshold_mm),
          update_interval_ms_(update_interval_ms),
          stable_delay_ms_(stable_delay_ms),
          echo_timeout_us_(echo_timeout_us) {}

    /**
     * @brief Initialize GPIOs.
     * @return true always (kept for API symmetry).
     */
    bool begin() {
        pinMode(TRIG_PIN, OUTPUT);
        pinMode(ECHO_PIN, INPUT);

        digitalWrite(TRIG_PIN, LOW);

        state_ = State::Idle;
        last_cycle_ms_ = millis();
        stable_start_ms_ = 0;

        raw_detected_ = false;
        stable_detected_ = false;
        has_new_sample_ = false;
        distance_mm_ = 0;

        return true;
    }

    /**
     * @brief Periodic non-blocking update.
     *
     * Must be called frequently from loop().
     */
    void update() {
        has_new_sample_ = false;

        const uint32_t now_ms = millis();
        const uint32_t now_us = micros();

        switch (state_) {
        case State::Idle:
            if (now_ms - last_cycle_ms_ >= update_interval_ms_) {
                digitalWrite(TRIG_PIN, HIGH);
                trig_start_us_ = now_us;
                state_ = State::TriggerPulse;
            }
            break;

        case State::TriggerPulse:
            if (now_us - trig_start_us_ >= kTriggerPulseUs) {
                digitalWrite(TRIG_PIN, LOW);
                state_ = State::WaitEchoRise;
                echo_wait_start_us_ = now_us;
            }
            break;

        case State::WaitEchoRise:
            if (digitalRead(ECHO_PIN) == HIGH) {
                echo_rise_us_ = now_us;
                state_ = State::WaitEchoFall;
            } else if (now_us - echo_wait_start_us_ > echo_timeout_us_) {
                resetCycle_(now_ms);
            }
            break;

        case State::WaitEchoFall:
            if (digitalRead(ECHO_PIN) == LOW) {
                echo_fall_us_ = now_us;
                state_ = State::Compute;
            } else if (now_us - echo_rise_us_ > echo_timeout_us_) {
                resetCycle_(now_ms);
            }
            break;

        case State::Compute:
            computeDistance_(now_ms);
            resetCycle_(now_ms);
            break;
        }
    }

    /**
     * @brief True if a new measurement has been completed.
     */
    bool hasNewSample() const { return has_new_sample_; }

    /**
     * @brief Latest measured distance in millimeters.
     */
    uint16_t distanceMm() const { return distance_mm_; }

    /**
     * @brief Raw detection (distance < threshold).
     */
    bool isRawDetected() const { return raw_detected_; }

    /**
     * @brief Stable detection (raw detected continuously for stableDelay).
     */
    bool isObjectDetected() const { return stable_detected_; }

    /**
     * @brief Set detection threshold (mm).
     */
    void setThresholdMm(uint16_t mm) { threshold_mm_ = mm; }

    /**
     * @brief Set measurement interval (ms).
     */
    void setUpdateIntervalMs(uint32_t ms) { update_interval_ms_ = ms; }

    /**
     * @brief Set stable detection delay (ms).
     */
    void setStableDelayMs(uint32_t ms) { stable_delay_ms_ = ms; }

private:
    static constexpr uint32_t kTriggerPulseUs = 12; // ≥ 10 µs

    void computeDistance_(uint32_t now_ms) {
        const uint32_t pulse_width_us = echo_fall_us_ - echo_rise_us_;

        // Distance (mm) = (pulse_us * 343 m/s) / 2
        // Simplified: distance_cm = pulse_us / 58
        distance_mm_ = static_cast<uint16_t>((pulse_width_us * 10UL) / 58UL);

        has_new_sample_ = true;
        raw_detected_ = (distance_mm_ > 0 && distance_mm_ < threshold_mm_);

        if (raw_detected_) {
            if (stable_start_ms_ == 0) {
                stable_start_ms_ = now_ms;
            }
            if (!stable_detected_ &&
                (now_ms - stable_start_ms_ >= stable_delay_ms_)) {
                stable_detected_ = true;
            }
        } else {
            stable_detected_ = false;
            stable_start_ms_ = 0;
        }
    }

    void resetCycle_(uint32_t now_ms) {
        state_ = State::Idle;
        last_cycle_ms_ = now_ms;
    }

    // Configuration
    uint16_t threshold_mm_;
    uint32_t update_interval_ms_;
    uint32_t stable_delay_ms_;
    uint32_t echo_timeout_us_;

    // FSM state
    State state_{State::Idle};

    uint32_t last_cycle_ms_{0};
    uint32_t stable_start_ms_{0};

    uint32_t trig_start_us_{0};
    uint32_t echo_wait_start_us_{0};
    uint32_t echo_rise_us_{0};
    uint32_t echo_fall_us_{0};

    // Measurement
    uint16_t distance_mm_{0};
    bool raw_detected_{false};
    bool stable_detected_{false};
    bool has_new_sample_{false};
};

} // namespace Hardware::Sensors
