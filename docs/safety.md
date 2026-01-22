# Safety Design

This document describes the safety-related design rules
of `hardware-lib`.

---

## Important Disclaimer

> **Software safety does not replace hardware safety.**

This library:
- does NOT provide certified safety
- does NOT replace emergency stop circuits
- does NOT guarantee fail-safe behavior in all conditions

Hardware safety mechanisms are still required.

---

## SafetyButton

### Purpose

`SafetyButton` represents an **authority input**,
typically operated by an aidant or supervisor.

It is used to:
- stop a system
- force a safe state
- recover control

---

### Key Rules

- `SafetyButton` can **never be disabled**
- it remains active regardless of application state
- it must not be used for normal interaction

These rules are enforced by design.

---

## VERY_LONG Press (Safety Cut)

`VERY_LONG` press is typically used as a **safety cut**.

Characteristics:
- requires a long, intentional action
- unlikely to be triggered accidentally
- suitable for emergency or override actions

Typical threshold: 3 seconds or more.

---

## Callback Recommendation

Safety actions should preferably use callbacks:

```cpp
safetyButton.onEvent([](Button::Event e) {
    if (e == Button::Event::VERY_LONG) {
        // emergency stop
    }
});
```

This ensures:
- immediate reaction
- centralized safety logic
- no dependency on polling order

---

## Summary

Safety in `hardware-lib` is based on:
- explicit authority inputs
- separation from user interaction
- intentional gestures
- simple and predictable rules
