#pragma once
#include <Arduino.h>

namespace Hardware {
namespace Inputs {

/**
 * @class Button
 * @brief Generic user interaction button with accessibility support.
 *
 * This class represents a generic hardware button intended for
 * **user interaction**.
 *
 * Design goals:
 * - non-blocking behavior
 * - debounced input
 * - explicit event generation
 * - accessibility support
 *
 * This class MUST NOT be used for safety-critical actions.
 * For safety or authority actions, use @ref SafetyButton instead.
 */
class Button {
public:
    /**
     * @brief Discrete button events.
     */
    enum class Event {
        NONE,
        SHORT,
        DOUBLE_CLICK,
        LONG,
        VERY_LONG
    };

    /**
     * @brief Electrical wiring type.
     */
    enum class Wiring {
        NO, ///< Normally Open
        NC  ///< Normally Closed
    };

    /**
     * @brief Trigger mode defining how intention is detected.
     */
    enum class TriggerMode {
        /**
         * Classic behavior based on press duration and release.
         */
        LEVEL,

        /**
         * Accessibility-oriented behavior.
         *
         * An event is generated as soon as the button is pressed.
         * Release and press duration are ignored.
         */
        RISING_EDGE
    };

    /**
     * @brief Event callback type.
     */
    using Callback = void (*)(Event);

    /**
     * @brief Construct a Button.
     *
     * @param pin Arduino pin (e.g. D1)
     * @param wiring Electrical wiring (NO / NC)
     * @param triggerMode Trigger mode (LEVEL or RISING_EDGE)
     * @param debounceMs Debounce time in milliseconds
     * @param longMs Threshold for LONG event
     * @param veryLongMs Threshold for VERY_LONG event
     * @param doubleClickMs Maximum delay between clicks
     */
    explicit Button(
        uint8_t pin,
        Wiring wiring = Wiring::NO,
        TriggerMode triggerMode = TriggerMode::LEVEL,
        unsigned long debounceMs = 50,
        unsigned long longMs = 800,
        unsigned long veryLongMs = 3000,
        unsigned long doubleClickMs = 400
    );

    virtual ~Button() = default;

    /**
     * @brief Initialize the hardware pin.
     *
     * Must be called once before update().
     */
    void begin();

    /**
     * @brief Update the button state.
     *
     * This method must be called regularly from the main loop.
     * It is non-blocking.
     */
    virtual void update();

    /**
     * @brief Register an event callback.
     *
     * The callback is called whenever a button event is generated.
     */
    void onEvent(Callback cb);

    /**
     * @brief Enable the button.
     *
     * When disabled, no events are generated.
     */
    virtual void enable();

    /**
     * @brief Disable the button.
     *
     * @param allowSafety If true, VERY_LONG events may still be allowed.
     */
    virtual void disable(bool allowSafety = true);

    /**
     * @brief Check if the button is enabled.
     */
    bool isEnabled() const;

    /**
     * @brief Check if the button is currently pressed.
     */
    bool isPressed() const;

    // Polling helpers
    bool wasShortPressed();
    bool wasDoubleClicked();
    bool wasLongPressed();
    bool wasVeryLongPressed();

protected:
    /**
     * @brief Emit a button event.
     *
     * This method handles enable/disable logic and callbacks.
     */
    virtual void emit(Event e);

    int readLogicalState() const;

protected:
    uint8_t pin;
    Wiring wiring;
    TriggerMode triggerMode;

    private:
    // =========================
    // Internal state
    // =========================

    int debouncedState {HIGH};
    int lastReading {HIGH};

    unsigned long lastDebounceTime {0};
    unsigned long debounceDelay {0};

    unsigned long pressStartTime {0};
    unsigned long releaseTime {0};

    unsigned long longThreshold {0};
    unsigned long veryLongThreshold {0};
    unsigned long doubleClickDelay {0};

    bool pressInProgress {false};
    bool waitingSecondClick {false};

    bool enabled {true};
    bool allowSafetyEvent {true};

    Event lastEvent {Event::NONE};
    Callback callback {nullptr};

};

} // namespace Inputs
} // namespace Hardware
