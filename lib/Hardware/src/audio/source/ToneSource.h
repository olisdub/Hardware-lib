#pragma once

#include <math.h>
#include <audio/source/IAudioSource.h>

/**
 * @brief Simple sine tone source (PCM16 mono)
 */
class ToneSource : public IAudioSource {
public:
  ToneSource(float freqHz,
             uint32_t sampleRate,
             float amplitude,
             uint32_t durationMs)
  : _freq(freqHz),
    _sampleRate(sampleRate),
    _amplitude(amplitude)
  {
    _totalSamples =
      (sampleRate * durationMs) / 1000;
  }

  size_t read(int16_t* out, size_t maxSamples) override {
    if (eof()) return 0;

    size_t remaining = _totalSamples - _generated;
    size_t count = min(maxSamples, remaining);

    const float phaseInc =
      2.0f * M_PI * _freq / _sampleRate;

    for (size_t i = 0; i < count; i++) {
      float s = sinf(_phase) * _amplitude;
      out[i] = static_cast<int16_t>(s * 32767.0f);

      _phase += phaseInc;
      if (_phase >= 2.0f * M_PI) {
        _phase -= 2.0f * M_PI;
      }
    }

    _generated += count;
    return count;
  }

  bool eof() const override {
    return _generated >= _totalSamples;
  }

  uint32_t sampleRate() const override {
    return _sampleRate;
  }

private:
  float    _freq;
  float    _amplitude;
  uint32_t _sampleRate;

  uint32_t _totalSamples = 0;
  uint32_t _generated    = 0;
  float    _phase        = 0.0f;
};
