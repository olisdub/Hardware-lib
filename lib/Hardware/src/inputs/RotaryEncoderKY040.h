#pragma once

#include <Arduino.h>

/**
 * @brief Simple polling rotary encoder driver (KY-040).
 *
 * No audio logic here.
 * Just returns rotation direction.
 */
template<uint8_t PIN_CLK, uint8_t PIN_DT, uint8_t PIN_SW>
class RotaryEncoderKY040 {
public:
  void begin() {
    pinMode(PIN_CLK, INPUT_PULLUP);
    pinMode(PIN_DT,  INPUT_PULLUP);
    pinMode(PIN_SW,  INPUT_PULLUP);

    _lastClk = digitalRead(PIN_CLK);
  }

  /**
   * @brief Read rotation delta.
   * @return +1 clockwise, -1 counter-clockwise, 0 none
   */
  int8_t readDelta() {
    int clk = digitalRead(PIN_CLK);
    if (clk != _lastClk) {
      _lastClk = clk;

      // Direction
      if (digitalRead(PIN_DT) != clk) {
        return +1;
      } else {
        return -1;
      }
    }
    return 0;
  }

  bool buttonPressed() {
    static bool last = HIGH;
    bool now = digitalRead(PIN_SW);

    bool pressed = (last == HIGH && now == LOW);
    last = now;
    return pressed;
  }

private:
  int _lastClk = HIGH;
};
