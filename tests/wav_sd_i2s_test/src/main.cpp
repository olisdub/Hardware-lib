#include <Arduino.h>
#include <SPI.h>

#include <storage/sd/SdCard.h>
#include <storage/sd/SdFile.h>

#include <audio/wav/WavFile.h>
#include <audio/engine/AudioEngine.h>
#include <audio/i2s/Max98357a.h>
#include <audio/i2s/AudioOutputTask.h>

#include <ui/audio/VolumeController.h>
#include <inputs/RotaryEncoderKY040.h>
#include <audio/source/ToneSource.h>

// ─────────────────────────────
// Hardware
// ─────────────────────────────
static constexpr uint8_t SD_CS   = D10;
static constexpr uint8_t SPI_SCK = D4;
static constexpr uint8_t SPI_MISO= D0;
static constexpr uint8_t SPI_MOSI= D5;

SdCard<SD_CS> sd;

static constexpr uint8_t PIN_BCLK = D6;
static constexpr uint8_t PIN_LRC  = D7;
static constexpr uint8_t PIN_DIN  = D1;

using Amp = Max98357a<I2S_NUM_0, PIN_BCLK, PIN_LRC, PIN_DIN>;
Amp amp;

static constexpr uint8_t PIN_CLK = D2;
static constexpr uint8_t PIN_DT  = D3;
static constexpr uint8_t PIN_SW  = D9;

using Encoder = RotaryEncoderKY040<PIN_CLK, PIN_DT, PIN_SW>;
Encoder encoder;

// ─────────────────────────────
// Audio
// ─────────────────────────────
WavFile wav;
AudioEngine* engine = nullptr;
AudioOutputTask<Amp, AudioEngine>* audioTask = nullptr;
VolumeController volume;

constexpr float VOLUME_STEP = 0.05f;

static constexpr uint32_t SD_RETRY_MS = 3000;
uint32_t lastSdTry = 0;

// ─────────────────────────────
// Helpers
// ─────────────────────────────
bool openWav() {
  SdFile f = sd.openFile("/AUDIO/TEST.WAV");
  if (!f.isOpen()) return false;

  if (!wav.open(std::move(f))) return false;

  Serial.print("[WAV] SR=");
  Serial.print(wav.sampleRate());
  Serial.println(" Hz");

  if (!engine) {
    engine = new AudioEngine(wav.sampleRate());
    engine->setVolumeController(&volume);
    engine->fadeIn(300);
  }

  engine->setMusic(&wav);
  return true;
}

// ─────────────────────────────
// Setup
// ─────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(1000);

  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, SD_CS);
  encoder.begin();

  Serial.println("[SYSTEM] Boot");
}

// ─────────────────────────────
// Loop = UI + orchestration
// ─────────────────────────────
void loop() {
  const uint32_t now = millis();

  // ── Volume / UI
  if (int8_t d = encoder.readDelta()) {
    volume.applyDelta(d * VOLUME_STEP);   // 👈 PAS DE VOLUME
    if (engine) {
      engine->playSfx(new ToneSource(
        1000.0f,
        engine->sampleRate(),
        0.2f,
        5
      ));
    }
  }

  if (encoder.buttonPressed()) {
    volume.toggleMute();
  }

  // ── SD retry
  if (!sd.isReady() && now - lastSdTry > SD_RETRY_MS) {
    lastSdTry = now;
    SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, SD_CS);
    if (sd.begin()) {
      Serial.println("[SD] Ready");
    }
  }

  if (!sd.isReady()) return;

  // ── WAV loop
  if (!wav.isOpen() || wav.eof()) {
    if (openWav()) {
      Serial.println("[WAV] Playing");
    }
  }

  // ── Start audio once
  if (engine && !audioTask) {
    amp.begin(engine->sampleRate());
    audioTask = new AudioOutputTask<Amp, AudioEngine>(amp, *engine);
    audioTask->start("AudioOut");
    Serial.println("[AUDIO] Started");
  }

  delay(1);
}
