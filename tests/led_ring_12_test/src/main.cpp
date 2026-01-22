#include <Arduino.h>

#include <outputs/leds/FastLedStripDevice.h>
#include <outputs/leds/layouts/RingLayout.h>
#include <outputs/leds/PixelSurface.h>
#include <outputs/leds/PixelMapper.h>
#include <outputs/leds/animations/BreathingAnimation.h>
#include <outputs/leds/animations/ChaseAnimation.h>
#include <outputs/leds/animations/FlashAnimation.h>

#include <ui/led/AnimationEngine.h>
#include <ui/led/IClock.h>



static constexpr uint8_t  RING_LED_PIN   = D2;
static constexpr uint16_t RING_LED_COUNT = 12;

using namespace Hardware::UI;

// -----------------------------------------------------------------------------
// Animations de test
// -----------------------------------------------------------------------------
Animation::BreathingAnimation breathing(
  CRGB::Blue,   // couleur
  2.5f          // période en secondes
);

Animation::ChaseAnimation chase(
  CRGB::Blue,  // couleur
  6.0f,        // vitesse : 6 pixels / seconde
  3            // traînée de 3 LEDs
);

Animation::FlashAnimation flash(CRGB::White, 120);
uint32_t lastFlash = 0;
// -----------------------------------------------------------------------------
// Instances matérielles
// -----------------------------------------------------------------------------
Leds::RingLayout layout(RING_LED_COUNT);
Leds::PixelMapper mapper(RING_LED_COUNT);
Leds::PixelSurface surface(RING_LED_COUNT);

Leds::FastLedStripDevice<RING_LED_PIN> ledDevice(
  RING_LED_COUNT,
  mapper
);

// -----------------------------------------------------------------------------
// Animation engine
// -----------------------------------------------------------------------------
Animation::MillisClock uiClock;
Animation::AnimationEngine engine(surface, layout, uiClock);

// -----------------------------------------------------------------------------
// Arduino lifecycle
// -----------------------------------------------------------------------------
void setup() {
  ledDevice.begin();
  engine.setBase(&chase);
}

void loop() {
  engine.tick();
  ledDevice.show(surface);

  
  uint32_t now = millis();
  if (now - lastFlash > 2000) {
    lastFlash = now;
    engine.triggerOverlay(&flash);
  }
}
