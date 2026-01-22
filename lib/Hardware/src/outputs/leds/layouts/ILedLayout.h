#pragma once
#include <stdint.h>

namespace Hardware::UI::Leds {

class ILedLayout {
public:
  virtual ~ILedLayout() = default;
  virtual uint16_t count() const = 0;
};

}
