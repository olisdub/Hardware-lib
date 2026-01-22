#pragma once

#include <FastLED.h>
#include <math.h>

#include <outputs/leds/animations/IAnimation.h>
#include <outputs/leds/layouts/ILedLayout.h>
#include <outputs/leds/PixelSurface.h>
#include <ui/led/FrameContext.h>

namespace Hardware::UI::Animation {

/**
 * @class ChaseAnimation
 * @brief Moving light (chase / scanner) animation.
 *
 * A bright pixel moves along the LED layout at a constant speed.
 * Optional fading tail can be enabled.
 *
 * Works on:
 *  - LED strips (linear)
 *  - LED rings (wrap-around)
 */
class ChaseAnimation : public IAnimation {
public:
  /**
   * @param color  Color of the leading pixel
   * @param speed  Speed in pixels per second
   * @param tail   Length of fading tail (0 = no tail)
   */
  ChaseAnimation(const CRGB& color,
                 float speed,
                 uint8_t tail = 0)
    : color_(color),
      speed_(speed),
      tail_(tail) {}

  void start(const FrameContext&) override {
    position_ = 0.0f;
  }

  void render(const FrameContext& ctx,
              const Leds::ILedLayout& layout,
              Leds::PixelSurface& out) override {

    const uint16_t count = layout.count();
    if (count == 0) return;

    // Advance position using delta time
    const float dt = ctx.dtMs * 0.001f; // ms -> seconds
    position_ += speed_ * dt;

    // Wrap around (ring or strip logic unified)
    while (position_ >= count) {
      position_ -= count;
    }
    while (position_ < 0.0f) {
      position_ += count;
    }

    const int head = static_cast<int>(position_);

    // Clear surface
    out.clear();

    // Draw head
    out[head] = color_;

    // Draw tail (if any)
    for (uint8_t i = 1; i <= tail_; ++i) {
      int idx = head - i;
      if (idx < 0) idx += count;

      CRGB c = color_;
      uint8_t fade = 255 - (255 * i / (tail_ + 1));
      c.nscale8_video(fade);
      out[idx] = c;
    }
  }

private:
  CRGB   color_;
  float  speed_;     // pixels per second
  uint8_t tail_;     // number of trailing pixels
  float  position_ {0.0f};
};

} // namespace Hardware::UI::Animation
