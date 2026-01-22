#pragma once
#include<ui/led/FrameContext.h>
#include<outputs/leds/PixelSurface.h>
#include<outputs/leds/layouts/ILedLayout.h>

namespace Hardware::UI::Animation {

class IAnimation {
public:
  virtual ~IAnimation() = default;

  virtual void start(const FrameContext&) {}
  virtual void stop(const FrameContext&) {}

  virtual void render(const FrameContext& ctx,
                      const Leds::ILedLayout& layout,
                      Leds::PixelSurface& out) = 0;

  // true pour une animation one-shot terminée
  virtual bool finished() const { return false; }
};

} // namespace
