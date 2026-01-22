#pragma once

#include "BleState.h"
#include "LinkState.h"

namespace CommonUI::Link {

/**
 * @brief Map BLE transport states to transport-agnostic LinkState.
 */
inline LinkState mapBleToLinkState(BleState s) {
    switch (s) {
        case BleState::BOOT:             return LinkState::Booting;
        case BleState::SCANNING:         return LinkState::Searching;
        case BleState::CONNECTING:       return LinkState::Connecting;
        case BleState::ADVERTISING:      return LinkState::Waiting;

        case BleState::CONNECTED:
        case BleState::CLIENT_CONNECTED: return LinkState::Connected;

        case BleState::DISCONNECTED:     return LinkState::Disconnected;
        case BleState::ERROR:            return LinkState::Error;
        default:                         return LinkState::Error;
    }
}

} // namespace CommonUI::Link
