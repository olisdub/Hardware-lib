#pragma once
#include <vector>
#include <FastLED.h>

namespace Hardware::UI::Leds {

class PixelSurface {
public:
  explicit PixelSurface(uint16_t count)
    : pixels_(count, CRGB::Black) {}

  uint16_t size() const {
    return pixels_.size();
  }

  void clear() {
    fill_solid(pixels_.data(), pixels_.size(), CRGB::Black);
  }

  CRGB& operator[](uint16_t i) {
    return pixels_[i];
  }

  const CRGB& operator[](uint16_t i) const {
    return pixels_[i];
  }

  CRGB* data() {
    return pixels_.data();
  }

private:
  std::vector<CRGB> pixels_;
};

} // namespace Hardware::UI::Leds
