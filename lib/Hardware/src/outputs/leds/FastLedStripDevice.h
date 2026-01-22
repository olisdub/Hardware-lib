#pragma once
#include <FastLED.h>
#include "PixelSurface.h"
#include "PixelMapper.h"

namespace Hardware::UI::Leds {

template<uint8_t DATA_PIN>
class FastLedStripDevice {
public:
  explicit FastLedStripDevice(uint16_t count, PixelMapper mapper)
    : count_(count), mapper_(mapper), physical_(count) {}

  void begin() {
    FastLED.addLeds<WS2812, DATA_PIN, GRB>(physical_.data(), count_);
    FastLED.clear();
    FastLED.show();
  }

  void show(const PixelSurface& surface) {
    for (uint16_t i = 0; i < count_; ++i) {
      uint16_t p = mapper_.physicalIndex(i);
      physical_[p] = surface[i];
    }
    FastLED.show();
  }

private:
  uint16_t count_;
  PixelMapper mapper_;
  std::vector<CRGB> physical_;
};

} // namespace
