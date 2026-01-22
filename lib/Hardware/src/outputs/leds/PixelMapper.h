#pragma once
#include <stdint.h>

namespace Hardware::UI::Leds {

class PixelMapper {
public:
  explicit PixelMapper(uint16_t count) : count_(count) {}

  uint16_t physicalIndex(uint16_t logical) const {
    return logical % count_;
  }

private:
  uint16_t count_;
};

}
