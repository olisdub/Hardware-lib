#include <Arduino.h>
#include <math.h>

#include <audio/i2s/Max98357a.h>
#include <audio/buffer/AudioRingBuffer.h>
#include <audio/i2s/AudioOutputTask.h>

// ─────────────────────────────────────────────
// Pins (XIAO ESP32-C3)
// ─────────────────────────────────────────────
static constexpr uint8_t PIN_BCLK = D6; // GPIO21
static constexpr uint8_t PIN_LRC  = D7; // GPIO20
static constexpr uint8_t PIN_DIN  = D1; // GPIO3

// ─────────────────────────────────────────────
// I2S output
// ─────────────────────────────────────────────
using Amp = Max98357a<I2S_NUM_0, PIN_BCLK, PIN_LRC, PIN_DIN>;
Amp amp;

// ─────────────────────────────────────────────
// Ring buffer (bytes)
// 8192 bytes ≈ 4096 samples mono ≈ 186 ms @ 22050 Hz
// ─────────────────────────────────────────────
static constexpr size_t RB_BYTES = 8192;
AudioRingBuffer<RB_BYTES> rb;

// I2S output task
AudioOutputTask<Amp, RB_BYTES> outTask(amp, rb);

// ─────────────────────────────────────────────
// Audio config
// ─────────────────────────────────────────────
static constexpr uint32_t SAMPLE_RATE = 22050;
static constexpr float AMPLITUDE = 0.05f;

// PCM buffer (mono 16-bit)
static constexpr size_t FRAMES = 256;
static int16_t pcm[FRAMES];

// Phase accumulator
static float phase = 0.0f;
static constexpr float TWO_PI_F = 6.28318530718f;

// ─────────────────────────────────────────────
// Melody definition
// ─────────────────────────────────────────────
struct Note {
  float freq;           // Hz (0 = silence)
  uint32_t durationMs;  // duration
};

static constexpr Note MELODY[] = {
  {261.63f, 400}, // DO
  {293.66f, 400}, // RE
  {329.63f, 400}, // MI
  {293.66f, 400}, // RE
  {261.63f, 600}, // DO
  {0.0f,   300},  // silence
  {261.63f, 400}, // DO
  {329.63f, 400}, // MI
  {392.00f, 400}, // SOL
  {261.63f, 800}, // DO
};

static constexpr size_t MELODY_LEN =
  sizeof(MELODY) / sizeof(MELODY[0]);

size_t currentNote = 0;
uint32_t noteStartMs = 0;
float currentFreq = MELODY[0].freq;

// Logs
static constexpr uint32_t LOG_PERIOD_MS = 2000;
uint32_t lastLogMs = 0;

// ─────────────────────────────────────────────
// Audio generation
// ─────────────────────────────────────────────
void fillSineBuffer(float freq) {
  if (freq <= 0.0f) {
    // Silence
    memset(pcm, 0, sizeof(pcm));
    return;
  }

  const float phaseInc = TWO_PI_F * (freq / (float)SAMPLE_RATE);

  for (size_t i = 0; i < FRAMES; i++) {
    float s = sinf(phase) * AMPLITUDE;
    pcm[i] = (int16_t)(s * 28000.0f); // headroom

    phase += phaseInc;
    if (phase >= TWO_PI_F) phase -= TWO_PI_F;
  }
}

// ─────────────────────────────────────────────
// Setup
// ─────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("[I2S TEST] Boot");
  Serial.print("[I2S TEST] Pins: BCLK=");
  Serial.print(PIN_BCLK);
  Serial.print(" LRC=");
  Serial.print(PIN_LRC);
  Serial.print(" DIN=");
  Serial.println(PIN_DIN);

  if (!amp.begin(SAMPLE_RATE)) {
    Serial.println("[I2S TEST] ❌ amp.begin failed");
    return;
  }
  Serial.println("[I2S TEST] ✅ I2S started");

  if (!outTask.start("AudioOut", 4096, 2)) {
    Serial.println("[I2S TEST] ❌ outTask.start failed");
    return;
  }
  Serial.println("[I2S TEST] ✅ Output task started");

  noteStartMs = millis();
}

// ─────────────────────────────────────────────
// Loop (producer)
// ─────────────────────────────────────────────
void loop() {
  if (!amp.isReady()) return;

  uint32_t now = millis();

  // Change note if duration elapsed
  if (now - noteStartMs >= MELODY[currentNote].durationMs) {
    noteStartMs = now;
    currentNote = (currentNote + 1) % MELODY_LEN;
    currentFreq = MELODY[currentNote].freq;

    Serial.print("[I2S TEST] Note ");
    Serial.print(currentNote);
    Serial.print(" freq=");
    Serial.println(currentFreq);
  }

  // Keep ring buffer filled (non-blocking)
  const size_t bytesPerBlock = sizeof(pcm);
  while (rb.availableToWrite() >= bytesPerBlock) {
    fillSineBuffer(currentFreq);
    rb.push(reinterpret_cast<const uint8_t*>(pcm), bytesPerBlock);
  }

  // Periodic status log
  if (now - lastLogMs >= LOG_PERIOD_MS) {
    lastLogMs = now;
    Serial.print("[I2S TEST] rb: read=");
    Serial.print(rb.availableToRead());
    Serial.print(" write=");
    Serial.println(rb.availableToWrite());
  }

  // Friendly yield
  delay(1);
}
