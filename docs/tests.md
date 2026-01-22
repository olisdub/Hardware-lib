# Hardware Tests

This document describes the hardware tests provided
with `hardware-lib`.

Each test is an **independent PlatformIO project**.

---

## Test Philosophy

Hardware tests are designed to:
- validate real hardware behavior
- demonstrate intended usage
- serve as executable documentation

They are not unit tests, but **integration tests**.

---

## user_button_test

### Purpose
Demonstrates accessible user interaction.

Characteristics:
- uses `Button`
- trigger mode: `RISING_EDGE`
- validates intention immediately

Typical output:
```
[USER] INTENTION DETECTEE
```

---

## normal_button_test

### Purpose
Demonstrates classic button behavior.

Characteristics:
- uses `Button`
- trigger mode: `LEVEL`
- supports SHORT, DOUBLE, LONG, VERY_LONG

Suitable for:
- classic buttons
- non-accessible interfaces
- reference behavior

---

## safety_button_test

### Purpose
Demonstrates safety and authority handling.

Characteristics:
- uses `SafetyButton`
- demonstrates callback-based usage
- uses `VERY_LONG` as safety cut

Typical output:
```
!!! SAFETY CUT TRIGGERED !!!
```

---

## How to run a test

Each test can be compiled and uploaded independently:

```bash
pio run
pio run -t upload
```

Tests must be opened via **PlatformIO → Open Project**.

---

## Summary

- tests validate real hardware
- each test has a clear responsibility
- tests serve as reference implementations
