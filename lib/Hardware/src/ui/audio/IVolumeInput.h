#pragma once

#include <stdint.h>

/**
 * @brief Logical volume input (encoder, buttons, remote, etc.)
 */
class IVolumeInput {
public:
  virtual ~IVolumeInput() = default;

  /**
   * @brief Poll input and return delta.
   * @return signed delta (+1, -1, 0)
   */
  virtual int8_t readDelta() = 0;

  /**
   * @brief Optional button press (mute, action)
   */
  virtual bool buttonPressed() = 0;
};
