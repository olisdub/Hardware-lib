#pragma once
#include "Button.h"

namespace Hardware {
namespace Inputs {

/**
 * @class SafetyButton
 * @brief Authority / safety button.
 *
 * This class represents a safety or authority input,
 * typically operated by an **aidant or supervisor**.
 *
 * Key rules:
 * - can never be disabled
 * - remains active regardless of application state
 * - intended for safety or override actions
 *
 * This class should typically use VERY_LONG events
 * to trigger safety cuts.
 */
class SafetyButton : public Button {
public:
    /**
     * @brief Construct a SafetyButton.
     *
     * @param pin Arduino pin (e.g. D1)
     * @param wiring Electrical wiring (NO / NC)
     * @param debounceMs Debounce time in milliseconds
     * @param longMs Threshold for LONG event
     * @param veryLongMs Threshold for VERY_LONG event
     */
    explicit SafetyButton(
        uint8_t pin,
        Wiring wiring = Wiring::NO,
        unsigned long debounceMs = 50,
        unsigned long longMs = 800,
        unsigned long veryLongMs = 3000
    );

    /**
     * @brief Enable the safety button.
     *
     * This method always forces the button to remain enabled.
     */
    void enable() override;

    /**
     * @brief Disable the safety button.
     *
     * This method is intentionally ignored.
     * A SafetyButton can never be disabled.
     */
    void disable(bool allowSafety = true) override;
};

} // namespace Inputs
} // namespace Hardware
