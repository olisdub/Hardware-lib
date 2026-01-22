#pragma once
#include "ILedLayout.h"

namespace Hardware::UI::Leds {

class RingLayout : public ILedLayout {
public:
  explicit RingLayout(uint16_t count) : count_(count) {}
  uint16_t count() const override { return count_; }

private:
  uint16_t count_;
};

}
