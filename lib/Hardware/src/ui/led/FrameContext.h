#pragma once
#include <stdint.h>

namespace Hardware::UI::Animation {

struct FrameContext {
  uint32_t nowMs = 0;
  float dtMs = 0.0f;
};

}
