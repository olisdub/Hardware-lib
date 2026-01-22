#pragma once
#include <stdint.h>
#include <Arduino.h>

namespace Hardware::UI::Animation {

class IClock {
public:
  virtual ~IClock() = default;
  virtual uint32_t nowMs() const = 0;
};

class MillisClock : public IClock {
public:
  uint32_t nowMs() const override { return millis(); }
};

}
