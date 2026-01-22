#pragma once

#include <stdint.h>
#include <stddef.h>

/**
 * @brief Generic audio source interface.
 *
 * Produces PCM16 mono samples at a fixed sample rate.
 * The consumer (engine/output) does NOT care about the source format.
 */
class IAudioSource {
public:
  virtual ~IAudioSource() = default;

  /**
   * @brief Read PCM16 mono samples.
   *
   * @param outSamples Buffer to write samples into
   * @param maxSamples Maximum number of samples to read
   * @return Number of samples written
   */
  virtual size_t read(int16_t* outSamples, size_t maxSamples) = 0;

  /**
   * @brief End-of-source indicator.
   *
   * @return true if no more samples will be produced
   */
  virtual bool eof() const = 0;

  /**
   * @brief Sample rate of this source (Hz).
   */
  virtual uint32_t sampleRate() const = 0;
};
