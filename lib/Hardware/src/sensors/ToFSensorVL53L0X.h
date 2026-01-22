#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <VL53L0X.h>

namespace Hardware::Sensors {

/**
 * @brief Non-blocking VL53L0X Time-of-Flight distance sensor.
 *
 * Design goals:
 * - Hardware driver only (no CommonUI dependency)
 * - Non-blocking update() (no delay(); no long waits for a measurement)
 * - Compile-time I2C pins via template parameters
 *
 * Implementation note:
 * The Pololu VL53L0X library is used for init()/configuration. However, instead
 * of calling readRangeContinuousMillimeters() (which may wait), update() polls
 * a "result ready" register and only reads the distance when a new sample is
 * available.
 *
 * @tparam SDA_PIN I2C SDA pin (GPIO number / Arduino pin constant)
 * @tparam SCL_PIN I2C SCL pin (GPIO number / Arduino pin constant)
 */
template<uint8_t SDA_PIN, uint8_t SCL_PIN>
class ToFSensorVL53L0X {
public:
    /**
     * @brief Driver status.
     */
    enum class Status : uint8_t {
        NotInitialized,
        Ok,
        NotFound,
        I2CError
    };

    /**
     * @param threshold_mm Distance threshold for detection (raw).
     * @param interval_ms Minimum time between I2C polls.
     * @param stableDelay_ms Required duration of raw detection before stable detection becomes true.
     * @param continuous_period_ms Sensor internal ranging period (continuous mode).
     */
    explicit ToFSensorVL53L0X(
        uint16_t threshold_mm = 80,
        uint32_t interval_ms = 50,
        uint32_t stableDelay_ms = 2000,
        uint32_t continuous_period_ms = 50)
        : threshold_mm_(threshold_mm),
          update_interval_ms_(interval_ms),
          stable_delay_ms_(stableDelay_ms),
          continuous_period_ms_(continuous_period_ms) {}

    /**
     * @brief Initialize I2C and the VL53L0X sensor.
     * @return true on success.
     */
    bool begin() {
        wire_ = &Wire;
        wire_->begin(SDA_PIN, SCL_PIN);

        if (!sensor_.init()) {
            status_ = Status::NotFound;
            initialized_ = false;
            return false;
        }

        // Keep a small timeout for any internal lib operations.
        sensor_.setTimeout(20);
        sensor_.startContinuous(continuous_period_ms_);

        initialized_ = true;
        status_ = Status::Ok;
        last_poll_ms_ = 0;
        stable_start_ms_ = 0;
        raw_detected_ = false;
        stable_detected_ = false;
        has_new_sample_ = false;
        return true;
    }

    /**
     * @brief Periodic non-blocking update.
     *
     * Call as often as possible from loop(). The method will:
     * - rate limit I2C polling (update_interval_ms_)
     * - check if a new sensor sample is ready
     * - if ready, read the distance and update detection states
     */
    void update() {
        has_new_sample_ = false;

        if (!initialized_ || wire_ == nullptr) {
            return;
        }

        const uint32_t now = millis();
        if (now - last_poll_ms_ < update_interval_ms_) {
            return;
        }
        last_poll_ms_ = now;

        uint8_t irq_status = 0;
        if (!read8_(kRegResultInterruptStatus, irq_status)) {
            status_ = Status::I2CError;
            return;
        }

        // Bits [2:0] non-zero means “new sample ready” for ranging.
        if ((irq_status & 0x07) == 0) {
            return;
        }

        uint16_t range_mm = 0;
        if (!read16_(kRegResultRangeValueMm, range_mm)) {
            status_ = Status::I2CError;
            return;
        }

        // Clear interrupt so next sample can latch.
        (void)write8_(kRegSystemInterruptClear, 0x01);

        distance_mm_ = range_mm;
        has_new_sample_ = true;

        raw_detected_ = (distance_mm_ > 0 && distance_mm_ < threshold_mm_);

        // Stable detection timing
        if (raw_detected_) {
            if (stable_start_ms_ == 0) {
                stable_start_ms_ = now;
            }
            if (!stable_detected_ && (now - stable_start_ms_ >= stable_delay_ms_)) {
                stable_detected_ = true;
            }
        } else {
            stable_detected_ = false;
            stable_start_ms_ = 0;
        }

        status_ = Status::Ok;
    }

    /**
     * @brief True if begin() succeeded and the driver is running.
     */
    bool isInitialized() const { return initialized_; }

    /**
     * @brief Last driver status.
     */
    Status status() const { return status_; }

    /**
     * @brief True if update() read a new sample from the sensor.
     */
    bool hasNewSample() const { return has_new_sample_; }

    /**
     * @brief Latest measured distance (mm).
     */
    uint16_t distanceMm() const { return distance_mm_; }

    /**
     * @brief Instantaneous detection (distance < threshold).
     */
    bool isRawDetected() const { return raw_detected_; }

    /**
     * @brief Stable detection (raw detected continuously during stableDelay).
     */
    bool isObjectDetected() const { return stable_detected_; }

    /**
     * @brief Set raw detection threshold (mm).
     */
    void setThresholdMm(uint16_t mm) { threshold_mm_ = mm; }

    /**
     * @brief Set polling interval for update() (ms).
     */
    void setUpdateIntervalMs(uint32_t ms) { update_interval_ms_ = ms; }

    /**
     * @brief Set stability delay (ms).
     */
    void setStableDelayMs(uint32_t ms) { stable_delay_ms_ = ms; }

private:
    // VL53L0X default I2C address.
    static constexpr uint8_t kI2CAddr = 0x29;

    // Minimal set of registers needed to do “ready + read + clear” in continuous mode.
    // (VL53L0X result interrupt status)
    static constexpr uint8_t kRegResultInterruptStatus = 0x13;
    // Distance result is located inside RESULT_RANGE_STATUS block; commonly read at 0x1E.
    static constexpr uint8_t kRegResultRangeValueMm = 0x1E;
    // Clear interrupt register
    static constexpr uint8_t kRegSystemInterruptClear = 0x0B;

    bool read16_(uint8_t reg, uint16_t& out) {
        uint8_t hi = 0, lo = 0;
        if (!read8_(reg, hi)) return false;
        if (!read8_(static_cast<uint8_t>(reg + 1), lo)) return false;
        out = (static_cast<uint16_t>(hi) << 8) | lo;
        return true;
    }

    bool read8_(uint8_t reg, uint8_t& out) {
        if (wire_ == nullptr) {
            return false;
        }
        wire_->beginTransmission(kI2CAddr);
        wire_->write(reg);
        if (wire_->endTransmission(false) != 0) {
            return false;
        }
        if (wire_->requestFrom(int(kI2CAddr), 1) != 1) {
            return false;
        }
        out = wire_->read();
        return true;
    }

    bool write8_(uint8_t reg, uint8_t value) {
        if (wire_ == nullptr) {
            return false;
        }
        wire_->beginTransmission(kI2CAddr);
        wire_->write(reg);
        wire_->write(value);
        return wire_->endTransmission() == 0;
    }

    VL53L0X sensor_{}; // Used for init/config only.
    TwoWire* wire_{nullptr};

    bool initialized_{false};
    Status status_{Status::NotInitialized};

    uint32_t last_poll_ms_{0};
    uint32_t stable_start_ms_{0};

    uint16_t distance_mm_{0};
    uint16_t threshold_mm_{80};

    bool raw_detected_{false};
    bool stable_detected_{false};
    bool has_new_sample_{false};

    uint32_t update_interval_ms_{50};
    uint32_t stable_delay_ms_{2000};
    uint32_t continuous_period_ms_{50};
};

} // namespace Hardware::Sensors
