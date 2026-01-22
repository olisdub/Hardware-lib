#pragma once

#include <Arduino.h>
#include <atomic>

class VolumeController {
public:
  void setVolume(float v) {
    v = constrain(v, 0.0f, 1.0f);
    _volume.store(v, std::memory_order_relaxed);
  }

  void applyDelta(float delta) {
    float v = _volume.load(std::memory_order_relaxed);
    setVolume(v + delta);
  }

  float effectiveVolume() const {
    if (_muted) return 0.0f;
    float v = _volume.load(std::memory_order_relaxed);
    return v * v;   // courbe simple perceptuelle
  }

  void toggleMute() {
    _muted = !_muted;
  }

private:
  std::atomic<float> _volume { 1.0f };   // 👈 volume réel, jamais détruit
  bool _muted = false;
};
