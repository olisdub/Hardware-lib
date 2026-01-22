#pragma once

namespace CommonUI::Link {

/**
 * @brief BLE-specific states (transport layer).
 */
enum class BleState {
    BOOT,
    SCANNING,
    CONNECTING,
    CONNECTED,
    ADVERTISING,
    CLIENT_CONNECTED,
    DISCONNECTED,
    ERROR
};

inline const char* toString(BleState state) {
    switch (state) {
        case BleState::BOOT: return "BOOT";
        case BleState::SCANNING: return "SCANNING";
        case BleState::CONNECTING: return "CONNECTING";
        case BleState::CONNECTED: return "CONNECTED";
        case BleState::ADVERTISING: return "ADVERTISING";
        case BleState::CLIENT_CONNECTED: return "CLIENT_CONNECTED";
        case BleState::DISCONNECTED: return "DISCONNECTED";
        case BleState::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

} // namespace CommonUI::Link
