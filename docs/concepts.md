# Core Concepts

This document explains the core concepts and design decisions
behind the `hardware-lib` input library.

It is intended to help both **developers** and **AI tools**
understand *why* the library behaves the way it does.

---

## Button vs SafetyButton

### Button

The `Button` class is intended for **user interaction**.

Typical use cases:
- end users
- accessible interfaces
- non-safety-critical actions

Key properties:
- can be enabled or disabled by software
- supports accessibility-oriented trigger modes
- flexible usage (polling or callback)

---

### SafetyButton

The `SafetyButton` class is intended for **authority / aidant actions**.

Typical use cases:
- emergency stop
- recovery or override actions
- situations requiring human authority

Key properties:
- inherits from `Button`
- **can never be disabled**
- must remain active regardless of application state
- typically used with `VERY_LONG` press

> Safety and interaction must never be mixed.
> If an action is safety-critical, use `SafetyButton`.

---

## Events

Buttons generate discrete events:

- `SHORT`
- `DOUBLE_CLICK`
- `LONG`
- `VERY_LONG`

### Event guarantees

- each event is generated **exactly once**
- events are generated during `update()`
- no blocking delays are used
- no events are generated while disabled
  (except for `SafetyButton`)

---

## Trigger Modes

Trigger modes define **how intention is detected**.

---

### LEVEL

Classic button behavior.

Characteristics:
- depends on press duration
- requires press + release
- supports SHORT, DOUBLE, LONG, VERY_LONG

Typical use cases:
- classic buttons
- industrial panels
- aidant interfaces

Limitations:
- requires reliable release
- not suitable for users with involuntary pressure

---

### RISING_EDGE

Accessibility-oriented behavior.

Characteristics:
- event generated immediately on logical press
- duration and release are ignored
- debounce still applied

Typical use cases:
- users with reduced motor control
- large contact switches
- assistive devices

Design intent:
> Intention is validated as soon as the user manages to press.

---

## Polling vs Callback

The library supports two usage styles.

---

### Polling

```cpp
if (button.wasShortPressed()) {
    // action
}
```

Characteristics:
- explicit
- easy to read
- suitable for simple logic

---

### Callback

```cpp
button.onEvent(handler);
```

Characteristics:
- centralized handling
- immediate reaction
- recommended for safety-critical actions

---

## Design Rules (Invariants)

The following rules are enforced by design:

- `update()` must be called regularly
- no dynamic memory allocation
- no interrupt-based inputs
- no blocking delays
- safety behavior is explicit

These invariants ensure:
- predictable timing
- robustness
- ease of reasoning (human and AI)

---

## Summary

- `Button` = interaction
- `SafetyButton` = authority
- `LEVEL` = classic timing-based behavior
- `RISING_EDGE` = accessibility / intention-based behavior
- polling and callbacks are both supported
- safety is never implicit
