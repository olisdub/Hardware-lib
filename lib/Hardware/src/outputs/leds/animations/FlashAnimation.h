#pragma once

#include <FastLED.h>

#include <outputs/leds/animations/IAnimation.h>
#include <outputs/leds/layouts/ILedLayout.h>
#include <outputs/leds/PixelSurface.h>
#include <ui/led/FrameContext.h>

namespace Hardware::UI::Animation {

/**
 * @class FlashAnimation
 * @brief Short full-ring flash (one-shot overlay)
 */
class FlashAnimation : public IAnimation {
public:
  explicit FlashAnimation(const CRGB& color,
                          uint32_t durationMs = 150)
    : color_(color),
      durationMs_(durationMs) {}

  void start(const FrameContext& ctx) override {
    startMs_ = ctx.nowMs;
    done_ = false;
  }

  void render(const FrameContext& ctx,
              const Leds::ILedLayout& layout,
              Leds::PixelSurface& out) override {

    if (ctx.nowMs - startMs_ >= durationMs_) {
      done_ = true;
      return;
    }

    for (uint16_t i = 0; i < layout.count(); ++i) {
      out[i] = color_;
    }
  }

  bool finished() const override {
    return done_;
  }

private:
  CRGB color_;
  uint32_t durationMs_;
  uint32_t startMs_ {0};
  bool done_ {false};
};

} // namespace Hardware::UI::Animation
