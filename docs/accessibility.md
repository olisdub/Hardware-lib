# Accessibility Design

This document describes how `hardware-lib` is designed
to support **accessible user interaction**, especially
for users with reduced motor control.

---

## Target Users

The library is designed for users who may:
- have limited strength or precision
- experience involuntary movements
- keep pressure on a button unintentionally
- be unable to reliably release a button

---

## Core Principle

> **Intention matters more than timing.**

If a user manages to press a button,
their intention should be validated immediately,
without requiring precise timing or release.

---

## RISING_EDGE Trigger Mode

### Purpose

`RISING_EDGE` mode is specifically designed for accessibility.

Behavior:
- event is generated as soon as the button is pressed
- release is ignored
- press duration is ignored
- debounce is still applied

This ensures:
- no penalty if the hand stays on the button
- no requirement for fine motor control
- predictable and reassuring behavior

---

## Recommended Usage

### User interaction

```cpp
Button userButton(
    D1,
    Button::Wiring::NO,
    Button::TriggerMode::RISING_EDGE
);
```

This mode should be used for:
- large contact switches
- assistive interfaces
- any user-facing interaction

---

## What NOT to do

- Do not use `LEVEL` mode for users with involuntary pressure
- Do not rely on long press for accessibility
- Do not mix safety actions with user buttons

---

## Separation of Roles

- **Button** → user interaction
- **SafetyButton** → aidant / authority

This separation avoids:
- accidental safety triggers
- cognitive overload
- ambiguous behavior

---

## Summary

Accessibility in `hardware-lib` is achieved by:
- validating intention early
- minimizing physical constraints
- separating interaction from safety
- making behavior explicit and predictable
