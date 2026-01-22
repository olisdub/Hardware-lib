#include "SafetyButton.h"

namespace Hardware {
namespace Inputs {

SafetyButton::SafetyButton(
    uint8_t pin,
    Wiring wiring,
    unsigned long debounceMs,
    unsigned long longMs,
    unsigned long veryLongMs
)
    : Button(
        pin,
        wiring,
        TriggerMode::LEVEL,
        debounceMs,
        longMs,
        veryLongMs
    ) {}

// 🔒 SafetyButton can never be disabled
void SafetyButton::enable() {
    // Force enabled
    Button::enable();
}

void SafetyButton::disable(bool) {
    // Intentionally ignored
    // Safety button must remain active
}

} // namespace Inputs
} // namespace Hardware
