#pragma once

#include "IIndicator.h"

namespace CommonUI::UI {

/**
 * @class CompositeIndicator
 * @brief Composite UI indicator forwarding UiIntent to multiple indicators.
 *
 * This class implements the IIndicator interface and acts as a fan-out adapter,
 * forwarding each UiIntent to multiple underlying IIndicator instances.
 *
 * It enables multi-modal user feedback, such as:
 * - visual (status LED),
 * - audio (buzzer),
 * - textual or graphical (display),
 * without duplicating UI logic.
 *
 * Responsibilities:
 * - Receive UiIntent from higher-level logic (e.g. LinkStatus).
 * - Forward the intent to multiple child indicators.
 * - Preserve ordering and consistency across all indicators.
 *
 * Design notes:
 * - This class is fully hardware-agnostic and belongs to CommonUI.
 * - It does not interpret UiIntent; it only distributes it.
 * - It does not own the child indicators; lifetime is managed externally.
 * - No dynamic allocation or STL is used, making it safe for embedded systems.
 *
 * Typical usage:
 * @code
 * StatusLedIndicator<LED_PIN> ledIndicator(led);
 * BuzzerIndicator<BUZZER_PIN> buzzerIndicator(buzzer);
 *
 * CompositeIndicator composite(ledIndicator, buzzerIndicator);
 *
 * LinkStatus linkStatus(composite);
 * @endcode
 *
 * @note
 * This implementation supports exactly two indicators for simplicity.
 * It can be extended to support more indicators if needed.
 */
class CompositeIndicator : public IIndicator {
public:
    /**
     * @brief Construct a CompositeIndicator.
     *
     * @param a First indicator to receive UiIntent events.
     * @param b Second indicator to receive UiIntent events.
     *
     * @warning The referenced indicators must outlive this CompositeIndicator.
     */
    CompositeIndicator(IIndicator& a, IIndicator& b)
        : first_(a), second_(b) {}

    /**
     * @brief Forward a UI intent to all child indicators.
     *
     * This method forwards the given UiIntent to each contained indicator
     * in a deterministic order.
     *
     * @param intent The UI intention to propagate.
     */
    void set(UiIntent intent) override {
        first_.set(intent);
        second_.set(intent);
    }

private:
    /** Reference to the first child indicator. */
    IIndicator& first_;

    /** Reference to the second child indicator. */
    IIndicator& second_;
};

} // namespace CommonUI::UI
