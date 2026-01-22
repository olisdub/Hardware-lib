#pragma once

#include <vector>

#include <outputs/leds/PixelSurface.h>
#include <outputs/leds/layouts/ILedLayout.h>

#include <ui/led/IClock.h>
#include <ui/led/FrameContext.h>
#include <outputs/leds/animations/IAnimation.h>

namespace Hardware::UI::Animation {

class AnimationEngine {
public:
  AnimationEngine(Leds::PixelSurface& output,
                  const Leds::ILedLayout& layout,
                  const IClock& clock)
    : output_(output),
      layout_(layout),
      clock_(clock),
      overlaySurface_(output.size()) {}

  // ---------------------------------------------------------------------------
  // Base animation (stateful)
  // ---------------------------------------------------------------------------
  void setBase(IAnimation* anim) {
    if (base_ == anim) return;

    if (base_) {
      FrameContext ctx{clock_.nowMs(), 0};
      base_->stop(ctx);
    }

    base_ = anim;
    lastMs_ = clock_.nowMs();

    if (base_) {
      FrameContext ctx{lastMs_, 0};
      base_->start(ctx);
    }
  }

  // ---------------------------------------------------------------------------
  // Overlay animation (one-shot)
  // ---------------------------------------------------------------------------
  void triggerOverlay(IAnimation* anim) {
    if (!anim) return;

    FrameContext ctx{clock_.nowMs(), 0};
    anim->start(ctx);
    overlays_.push_back(anim);
  }

  // ---------------------------------------------------------------------------
  // Main tick
  // ---------------------------------------------------------------------------
  void tick() {
    const uint32_t now = clock_.nowMs();
    FrameContext ctx;
    ctx.nowMs = now;
    ctx.dtMs = float(now - lastMs_);
    lastMs_ = now;

    // Clear output
    output_.clear();

    // Render base animation
    if (base_) {
      base_->render(ctx, layout_, output_);
    }

    // Render overlays
    for (auto it = overlays_.begin(); it != overlays_.end(); ) {
      IAnimation* overlay = *it;

      overlaySurface_.clear();
      overlay->render(ctx, layout_, overlaySurface_);

      blendAdditive(output_, overlaySurface_);

      if (overlay->finished()) {
        overlay->stop(ctx);
        it = overlays_.erase(it);
      } else {
        ++it;
      }
    }
  }

private:
  // Simple additive blending (clamped)
  void blendAdditive(Leds::PixelSurface& base,
                     const Leds::PixelSurface& overlay) {
    const uint16_t n = base.size();
    for (uint16_t i = 0; i < n; ++i) {
      base[i].r = qadd8(base[i].r, overlay[i].r);
      base[i].g = qadd8(base[i].g, overlay[i].g);
      base[i].b = qadd8(base[i].b, overlay[i].b);
    }
  }

private:
  Leds::PixelSurface& output_;
  const Leds::ILedLayout& layout_;
  const IClock& clock_;

  IAnimation* base_ {nullptr};
  std::vector<IAnimation*> overlays_;

  Leds::PixelSurface overlaySurface_;
  uint32_t lastMs_ {0};
};

} // namespace Hardware::UI::Animation
