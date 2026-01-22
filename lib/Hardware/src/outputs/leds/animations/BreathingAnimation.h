#pragma once

#include <FastLED.h>
#include <math.h>

#include <outputs/leds/animations/IAnimation.h>
#include <outputs/leds/layouts/ILedLayout.h>
#include <outputs/leds/PixelSurface.h>
#include <ui/led/FrameContext.h>

namespace Hardware::UI::Animation {

/**
 * @class BreathingAnimation
 * @brief Smooth breathing (pulsing) animation.
 *
 * The brightness follows a sine curve over time:
 *  - non-blocking
 *  - frame-rate independent
 *  - works on ring or strip
 *
 * Typical usage:
 *   BreathingAnimation(CRGB::Blue, 0.5f);
 */
class BreathingAnimation : public IAnimation {
public:
  /**
   * @param color Base color of the breathing animation
   * @param periodSeconds Full breathing cycle duration (seconds)
   */
  explicit BreathingAnimation(const CRGB& color,
                              float periodSeconds = 2.0f)
    : baseColor_(color),
      period_(periodSeconds) {}

  void start(const FrameContext&) override {
    phase_ = 0.0f;
  }

  void render(const FrameContext& ctx,
              const Leds::ILedLayout& layout,
              Leds::PixelSurface& out) override {

    // Advance phase using delta time
    const float dt = ctx.dtMs * 0.001f; // ms -> seconds
    phase_ += dt * (2.0f * PI / period_);

    // Keep phase bounded
    if (phase_ > 2.0f * PI) {
      phase_ -= 2.0f * PI;
    }

    // Sine-based brightness [0..1]
    float s = (sinf(phase_) + 1.0f) * 0.5f;

    // Convert to FastLED scale [0..255]
    uint8_t brightness = static_cast<uint8_t>(s * 255.0f);

    // Apply to all pixels
    for (uint16_t i = 0; i < layout.count(); ++i) {
      CRGB c = baseColor_;
      c.nscale8_video(brightness);
      out[i] = c;
    }
  }

private:
  CRGB  baseColor_;
  float period_;   // seconds for a full cycle
  float phase_ {0.0f};
};

} // namespace Hardware::UI::Animation
