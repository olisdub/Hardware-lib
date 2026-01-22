# Audio Pipeline — hardware-lib

This document describes the **audio pipeline architecture** used in `hardware-lib`
(ESP32-C3 / Arduino / PlatformIO).

The goal is to provide a **stable, non-blocking, real-time audio system**
that supports:
- WAV playback from SD card
- SFX (tones, UI feedback)
- Volume control via rotary encoder
- I2S output (MAX98357A)

---

## 1. High-level architecture

```
SD Card
   │
   ▼
WavFile  (IAudioSource)
   │
   ├── Music (WAV PCM16)
   ├── SFX   (ToneSource, UI sounds)
   ▼
AudioEngine
   │
   ├── Mixing (music + SFX)
   ├── Volume control (single source of truth)
   └── Sample generation (PCM16 mono)
   ▼
AudioOutputTask (FreeRTOS task)
   │
   ├── Fixed cadence
   ├── Blocking I2S write
   └── No audio logic
   ▼
I2S → MAX98357A → Speaker
```

---

## 2. Responsibilities of each component

### WavFile
- Reads WAV files from SD card
- Supports **PCM16 mono or stereo**
- Converts stereo → mono if needed
- Implements `IAudioSource`
- No timing or buffering logic

**Invariant**
- `read()` returns *samples*, not bytes
- Must always try to fill the requested buffer

---

### IAudioSource
Common interface for all audio sources:
- `WavFile` (music)
- `ToneSource` (SFX, UI feedback)

Allows the `AudioEngine` to mix heterogeneous sources.

---

### AudioEngine
The **core audio authority**.

Responsibilities:
- Mixes all active audio sources
- Applies **volume exactly once**
- Generates PCM16 mono samples
- Knows the sample rate
- Decides what is audible and when

**Important rule**
> The volume MUST be applied here, and nowhere else.

---

### AudioOutputTask
Dedicated FreeRTOS task responsible for **audio timing**.

Responsibilities:
- Calls `AudioEngine::render()`
- Writes samples to I2S
- Uses **blocking `i2s_write()`**
- Enforces real-time cadence

**Explicit non-responsibilities**
- ❌ No volume logic
- ❌ No mixing
- ❌ No UI logic
- ❌ No delays

---

### MAX98357A (I2S output)
- Hardware DAC + amplifier
- Clocked by I2S
- Defines the real audio pace

---

## 3. Volume control design

### Rotary encoder
The rotary encoder provides:
- Direction: `+1` / `-1`
- **Not** a volume value

The delta must be scaled at the UI level:

```cpp
constexpr float VOLUME_STEP = 0.05f;
volume.applyDelta(delta * VOLUME_STEP);
```

---

### VolumeController
- Stores volume in `[0.0 ; 1.0]`
- `applyDelta()` modifies the **raw volume**
- `toggleMute()` masks output without destroying volume
- `effectiveVolume()` returns the final gain

**Key rule**
> `applyDelta()` must NEVER use `effectiveVolume()`

---

## 4. Timing & sample rate

- Typical configuration:
  - Sample rate: 44,100 Hz
  - Buffer size: 256 samples
  - Buffer duration: ~5.8 ms

- `AudioOutputTask` is paced by **blocking I2S writes**
- The engine must always keep up with this cadence

---

## 5. Common pitfalls (and how we avoid them)

| Pitfall | Solution |
|------|--------|
| WAV plays too slow | Correct sample units (samples vs bytes) |
| Glitches / noise | Blocking I2S writes |
| Volume mutes instantly | Scale encoder delta |
| SFX inaudible | Apply volume only once |
| Race conditions | No locks in audio path |

---

## 6. Architectural invariants (DO NOT BREAK)

- No `delay()` in audio code
- No audio logic in `loop()`
- AudioEngine is the only place where volume is applied
- AudioOutputTask must remain minimal and deterministic
- UI components must not assume audio timing

---

## 7. Current status

✔ Stable WAV playback  
✔ Stable SFX playback  
✔ Deterministic audio timing  
✔ Clean separation of concerns  

This version is tagged as a **stable audio pipeline baseline**.

---

## 8. Possible future extensions

- Logarithmic volume curve
- Ducking (music vs SFX)
- Crossfade between tracks
- Resampling (44.1 kHz → 48 kHz)
- Audio ↔ LED synchronization
- Audio unit tests / simulators
