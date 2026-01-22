#include "Button.h"

namespace Hardware {
namespace Inputs {

Button::Button(
    uint8_t p,
    Wiring w,
    TriggerMode mode,
    unsigned long debounceMs,
    unsigned long longMs,
    unsigned long veryLongMs,
    unsigned long doubleClickMs
)
    : pin(p),
      wiring(w),
      triggerMode(mode),
      debouncedState(HIGH),
      lastReading(HIGH),
      lastDebounceTime(0),
      debounceDelay(debounceMs),
      pressStartTime(0),
      releaseTime(0),
      longThreshold(longMs),
      veryLongThreshold(veryLongMs),
      doubleClickDelay(doubleClickMs),
      pressInProgress(false),
      waitingSecondClick(false),
      enabled(true),
      allowSafetyEvent(true),
      lastEvent(Event::NONE),
      callback(nullptr) {}

void Button::begin() {
    pinMode(pin, INPUT_PULLUP);
}

int Button::readLogicalState() const {
    int raw = digitalRead(pin);
    return (wiring == Wiring::NC) ? !raw : raw;
}

bool Button::isPressed() const {
    return debouncedState == LOW;
}

void Button::onEvent(Callback cb) {
    callback = cb;
}

void Button::enable() {
    enabled = true;
    allowSafetyEvent = true;
    lastEvent = Event::NONE;
    pressInProgress = false;
    waitingSecondClick = false;
}

void Button::disable(bool allowSafety) {
    enabled = false;
    allowSafetyEvent = allowSafety;
    lastEvent = Event::NONE;
    waitingSecondClick = false;
}

bool Button::isEnabled() const {
    return enabled;
}

void Button::emit(Event e) {
    if (!enabled) {
        if (!(allowSafetyEvent && e == Event::VERY_LONG)) {
            return;
        }
    }

    lastEvent = e;
    if (callback) {
        callback(e);
    }
}

void Button::update() {
    int reading = readLogicalState();

    if (reading != lastReading) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) >= debounceDelay) {
        if (reading != debouncedState) {
            debouncedState = reading;

            // 🔽 FRONT MONTANT LOGIQUE
            if (debouncedState == LOW) {

                // MODE ACCESSIBILITÉ
                if (triggerMode == TriggerMode::RISING_EDGE) {
                    emit(Event::SHORT);
                    pressInProgress = false;
                    waitingSecondClick = false;
                    lastReading = reading;
                    return;
                }

                // MODE CLASSIQUE
                pressStartTime = millis();
                pressInProgress = true;
            }

            // 🔼 RELÂCHEMENT
            else if (pressInProgress) {
                unsigned long duration = millis() - pressStartTime;
                pressInProgress = false;
                releaseTime = millis();

                if (duration >= veryLongThreshold) {
                    emit(Event::VERY_LONG);
                    waitingSecondClick = false;
                }
                else if (duration >= longThreshold) {
                    emit(Event::LONG);
                    waitingSecondClick = false;
                }
                else {
                    if (waitingSecondClick &&
                        (millis() - releaseTime) <= doubleClickDelay) {
                        emit(Event::DOUBLE_CLICK);
                        waitingSecondClick = false;
                    } else {
                        waitingSecondClick = true;
                    }
                }
            }
        }
    }

    // timeout double click → SHORT
    if (waitingSecondClick &&
        (millis() - releaseTime) > doubleClickDelay) {
        emit(Event::SHORT);
        waitingSecondClick = false;
    }

    lastReading = reading;
}

bool Button::wasShortPressed() {
    if (lastEvent == Event::SHORT) {
        lastEvent = Event::NONE;
        return true;
    }
    return false;
}

bool Button::wasDoubleClicked() {
    if (lastEvent == Event::DOUBLE_CLICK) {
        lastEvent = Event::NONE;
        return true;
    }
    return false;
}

bool Button::wasLongPressed() {
    if (lastEvent == Event::LONG) {
        lastEvent = Event::NONE;
        return true;
    }
    return false;
}

bool Button::wasVeryLongPressed() {
    if (lastEvent == Event::VERY_LONG) {
        lastEvent = Event::NONE;
        return true;
    }
    return false;
}

} // namespace Inputs
} // namespace Hardware
