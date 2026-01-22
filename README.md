# hardware-lib

Generic hardware input library for embedded projects,
designed with **accessibility** and **safety** in mind.

This library is used in projects involving:
- users with reduced motor control
- assistive devices
- safety-critical interactions

---

## Philosophy

- **Accessibility first**
- **Intention over timing**
- **Safety is explicit**
- **Non-blocking design**
- **Hardware-agnostic**

---

## Provided Components

### Button
Generic user interaction button.

Features:
- debounce
- NO / NC wiring
- two trigger modes:
  - `LEVEL` (classic)
  - `RISING_EDGE` (accessibility)

The `Button` class **can be enabled or disabled** by software.

---

### SafetyButton
Authority / aidant button.

Features:
- inherits from `Button`
- **can never be disabled**
- intended for safety or emergency actions
- typically uses `VERY_LONG` press

---

## Trigger Modes

### LEVEL
Classic behavior:
- SHORT
- DOUBLE_CLICK
- LONG
- VERY_LONG

Requires press + release and timing.

---

### RISING_EDGE
Accessibility-oriented behavior:
- event is generated as soon as the button is pressed
- release and duration are ignored

Designed for users who:
- may not reliably release a button
- may keep pressure involuntarily

---

## Quick Start

### User button (accessible)

```cpp
Button userButton(
    D1,
    Button::Wiring::NO,
    Button::TriggerMode::RISING_EDGE
);

userButton.begin();
```

---

### Safety button (aidant)

```cpp
SafetyButton safetyButton(D1);
safetyButton.begin();

safetyButton.onEvent([](Button::Event e) {
    if (e == Button::Event::VERY_LONG) {
        // emergency stop
    }
});
```

---

## What this library does NOT do

- no interrupt-based inputs
- no blocking delays
- no hardware safety certification
- no UI logic

---

## Tests

Hardware tests are provided as independent PlatformIO projects:

- `user_button_test`
- `normal_button_test`
- `safety_button_test`

See `docs/tests.md`.

---

## Projects using this library

- BEYBLADELAUNCHER
