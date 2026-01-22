#include "AudioEngine.h"

#include <cstring>     // memset
#include <algorithm>   // std::clamp

static_assert(sizeof(int16_t) == 2,
              "AudioEngine assumes 16-bit PCM samples");

// ───────────────────────────────────────────
// Construction
// ───────────────────────────────────────────

AudioEngine::AudioEngine(uint32_t sampleRate)
: _sampleRate(sampleRate) {
}

// ───────────────────────────────────────────
// Configuration
// ───────────────────────────────────────────

void AudioEngine::setMusic(IAudioSource* music) {
  _music = music;
}

void AudioEngine::setVolumeController(VolumeController* volume) {
  _volume = volume;
}

uint32_t AudioEngine::sampleRate() const {
  return _sampleRate;
}

// ───────────────────────────────────────────
// Playback control
// ───────────────────────────────────────────

void AudioEngine::playSfx(IAudioSource* sfx) {
  if (!sfx) return;
  _sfx.push_back(sfx);
}

void AudioEngine::fadeIn(uint32_t durationMs) {
  if (durationMs == 0) {
    _fadeGain = 1.0f;
    _fadeStep = 0.0f;
    return;
  }

  _fadeGain = 0.0f;
  const float totalSamples =
    (_sampleRate * durationMs) / 1000.0f;

  _fadeStep = 1.0f / totalSamples;
}

void AudioEngine::fadeOut(uint32_t durationMs) {
  if (durationMs == 0) {
    _fadeGain = 0.0f;
    _fadeStep = 0.0f;
    return;
  }

  _fadeGain = 1.0f;
  const float totalSamples =
    (_sampleRate * durationMs) / 1000.0f;

  _fadeStep = -1.0f / totalSamples;
}

// ───────────────────────────────────────────
// Audio processing
// ───────────────────────────────────────────

size_t AudioEngine::render(int16_t* out, size_t maxSamples) {
  // 1. Start from silence
  std::memset(out, 0, maxSamples * sizeof(int16_t));

  // 2. Mix background music
  if (_music && !_music->eof()) {
    int16_t tmp[maxSamples];
    size_t n = _music->read(tmp, maxSamples);

    for (size_t i = 0; i < n; i++) {
      out[i] += tmp[i];
    }
  }

  // 3. Mix sound effects
  bool sfxActive = false;

  for (auto it = _sfx.begin(); it != _sfx.end();) {
    IAudioSource* sfx = *it;

    if (sfx->eof()) {
      delete sfx;                 // owned by engine
      it = _sfx.erase(it);
      continue;
    }

    int16_t tmp[maxSamples];
    size_t n = sfx->read(tmp, maxSamples);

    for (size_t i = 0; i < n; i++) {
      out[i] += tmp[i];
    }

    sfxActive = true;
    ++it;
  }

  // 4. Apply ducking, fade and volume
  const float duckGain = sfxActive ? DUCK_GAIN : 1.0f;

  for (size_t i = 0; i < maxSamples; i++) {
    // Update fade envelope (sample-accurate)
    _fadeGain += _fadeStep;
    _fadeGain = std::clamp(_fadeGain, 0.0f, 1.0f);

    float gain = duckGain * _fadeGain;

    if (_volume) {
      gain *= _volume->effectiveVolume();
    }

    int32_t v = static_cast<int32_t>(out[i] * gain);
    out[i] = static_cast<int16_t>(
      std::clamp<int32_t>(v, -32768, 32767)
    );
  }

  return maxSamples;
}
