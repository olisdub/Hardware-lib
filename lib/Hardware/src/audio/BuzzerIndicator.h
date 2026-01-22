#pragma once

#include <ui/IIndicator.h>
#include "Buzzer.h"

namespace Hardware::Audio {

/**
 * @class BuzzerIndicator
 * @brief Adapter between CommonUI UiIntent and an active buzzer.
 *
 * This class implements the CommonUI::UI::IIndicator interface and translates
 * high-level, hardware-agnostic UI intentions (UiIntent) into audible feedback
 * patterns played by a Buzzer driver.
 *
 * Responsibilities:
 * - Receive UiIntent from CommonUI logic (e.g. LinkStatus).
 * - Map each intent to a distinct audible pattern.
 * - Delegate all timing and GPIO handling to the Buzzer driver.
 *
 * Accessibility notes:
 * - This indicator is designed primarily for visually impaired users.
 * - Each UiIntent is represented by a rhythm-based pattern rather than pitch,
 *   making it easy to distinguish states without visual feedback.
 * - Rhythmic patterns are preferred over melodies for clarity and robustness.
 *
 * Design notes:
 * - This class assumes the use of an **active buzzer**.
 * - It does not generate PWM or tones; only ON/OFF patterns are used.
 * - Timing is non-blocking and handled by Buzzer::update().
 * - The buzzer GPIO pin is fixed at compile time via a template parameter.
 *
 * Typical usage:
 * @code
 * static constexpr uint8_t BUZZER_PIN = D1;
 *
 * Buzzer<BUZZER_PIN> buzzer;
 * BuzzerIndicator<BUZZER_PIN> indicator(buzzer);
 *
 * LinkStatus linkStatus(indicator);
 * @endcode
 *
 * @tparam PIN GPIO pin connected to the buzzer control circuitry
 *             (directly or via a transistor/MOSFET).
 */
template<uint8_t PIN>
class BuzzerIndicator : public CommonUI::UI::IIndicator {
public:
    /**
     * @brief Construct a BuzzerIndicator.
     *
     * @param buzzer Reference to an initialized Buzzer driver.
     *               The buzzer must outlive this indicator.
     */
    explicit BuzzerIndicator(Buzzer<PIN>& buzzer)
        : buzzer_(buzzer) {}

    /**
     * @brief Apply a UI intent to the buzzer.
     *
     * This method translates a UiIntent into an audible feedback pattern.
     * Any previously active pattern is replaced immediately.
     *
     * @param intent The UI intention to render audibly.
     */
    void set(CommonUI::UI::UiIntent intent) override {
        switch (intent) {
            case CommonUI::UI::UiIntent::Off:
                // Silence the buzzer
                buzzer_.off();
                break;

            case CommonUI::UI::UiIntent::Activity:
                // Slow periodic beep: system is active or busy
                buzzer_.beep(100, 1900);
                break;

            case CommonUI::UI::UiIntent::On:
                // Short confirmation beep: stable and operational
                buzzer_.beep(100, 0);
                break;

            case CommonUI::UI::UiIntent::Warning:
                // Repeating double-beep pattern: non-critical issue
                buzzer_.beep(200, 200);
                break;

            case CommonUI::UI::UiIntent::Error:
                // Fast repeating beep: critical error state
                buzzer_.beep(100, 100);
                break;
        }
    }

private:
    /**
     * @brief Reference to the underlying buzzer driver.
     *
     * The Buzzer class handles all GPIO and timing details.
     * This adapter never accesses hardware directly.
     */
    Buzzer<PIN>& buzzer_;
};

} // namespace Hardware::Audio
