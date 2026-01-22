#pragma once

namespace CommonUI::UI {

/**
 * @enum UiIntent
 * @brief High-level user interface intentions.
 *
 * UiIntent represents abstract, user-facing intentions that describe
 * how the system should communicate its current state to the user.
 *
 * These intentions are:
 * - independent of any transport layer (BLE, WiFi, USB, etc.),
 * - independent of any hardware implementation (LED, buzzer, display),
 * - stable and minimal by design.
 *
 * UiIntent values are produced by semantic logic (e.g. LinkStatus)
 * and consumed by indicator implementations through the IIndicator interface.
 *
 * Design principles:
 * - User-centric: focuses on what the user should perceive or understand,
 *   not on internal technical states.
 * - Accessibility-first: intentions are designed to be representable through
 *   multiple sensory modalities (visual, audio, haptic).
 * - Low cardinality: a small, fixed set of intentions avoids cognitive overload
 *   and simplifies consistent feedback across indicators.
 *
 * Typical mapping examples:
 * - Activity → pulsing LED, slow beep
 * - On       → solid LED, confirmation beep
 * - Warning  → blinking LED, intermittent beep
 * - Error    → alternating LED, fast repeating beep
 *
 * @note
 * UiIntent is intentionally not exhaustive. Multiple internal or transport
 * states may map to the same UiIntent if they convey the same meaning to the user.
 */
enum class UiIntent {
    /**
     * @brief No user feedback.
     *
     * Indicates that the system should remain silent and inactive
     * from a user feedback perspective.
     */
    Off,

    /**
     * @brief System is active or busy.
     *
     * Represents transitional or non-interactive states such as
     * booting, scanning, connecting, or waiting.
     */
    Activity,

    /**
     * @brief System is operational and stable.
     *
     * Indicates a successful, ready, or connected state.
     */
    On,

    /**
     * @brief Non-critical issue or degraded state.
     *
     * Used for situations such as disconnection or temporary problems
     * that do not prevent operation but require user awareness.
     */
    Warning,

    /**
     * @brief Critical error state.
     *
     * Indicates a failure requiring immediate attention or intervention.
     */
    Error
};

} // namespace CommonUI::UI
