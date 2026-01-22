#pragma once

namespace CommonUI::Link {

/**
 * @brief Transport-agnostic link states.
 * These states represent the semantic phases of any link (BLE, WiFi, USB, etc.).
 */
enum class LinkState {
    Booting,
    Searching,
    Connecting,
    Waiting,
    Connected,
    Disconnected,
    Error
};

inline const char* toString(LinkState s) {
    switch (s) {
        case LinkState::Booting: return "Booting";
        case LinkState::Searching: return "Searching";
        case LinkState::Connecting: return "Connecting";
        case LinkState::Waiting: return "Waiting";
        case LinkState::Connected: return "Connected";
        case LinkState::Disconnected: return "Disconnected";
        case LinkState::Error: return "Error";
        default: return "Unknown";
    }
}

} // namespace CommonUI::Link
