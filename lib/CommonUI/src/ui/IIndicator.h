#pragma once

#include "UiIntent.h"

namespace CommonUI::UI {

/**
 * @class IIndicator
 * @brief Abstract interface for user feedback indicators.
 *
 * IIndicator defines a generic, hardware-agnostic contract for any component
 * capable of rendering a user-facing indication based on a UiIntent.
 *
 * This interface is the cornerstone of the CommonUI layer and enables a clean
 * separation between:
 * - application or link logic (e.g. LinkStatus),
 * - user-facing feedback mechanisms (LEDs, buzzers, displays, etc.).
 *
 * Implementations of this interface may provide feedback through various
 * modalities, including but not limited to:
 * - visual indicators (status LEDs, screens),
 * - audio indicators (buzzers, speakers),
 * - haptic indicators (vibration motors).
 *
 * Design principles:
 * - Transport-agnostic: no knowledge of BLE, WiFi, or any communication layer.
 * - Hardware-agnostic: no GPIO, timers, or drivers in this interface.
 * - Minimal contract: a single method to apply a UiIntent.
 *
 * Implementations are expected to be:
 * - non-blocking,
 * - lightweight,
 * - suitable for embedded environments.
 *
 * Typical usage:
 * @code
 * class MyIndicator : public IIndicator {
 * public:
 *     void set(UiIntent intent) override {
 *         // Translate intent into hardware-specific feedback
 *     }
 * };
 * @endcode
 *
 * Higher-level logic (e.g. LinkStatus) interacts exclusively with this
 * interface and is therefore completely decoupled from the underlying
 * hardware.
 */
class IIndicator {
public:
    /**
     * @brief Virtual destructor.
     *
     * Ensures proper cleanup when deleting derived indicator instances
     * through an IIndicator pointer or reference.
     */
    virtual ~IIndicator() = default;

    /**
     * @brief Apply a UI intention to the indicator.
     *
     * This method communicates a high-level UiIntent to the indicator,
     * which is responsible for rendering the corresponding user feedback.
     *
     * The call should be non-blocking. Any time-based behavior should be
     * handled internally by the implementation (e.g. via an update() method).
     *
     * @param intent The UI intention to apply.
     */
    virtual void set(UiIntent intent) = 0;
};

} // namespace CommonUI::UI
