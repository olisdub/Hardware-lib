#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include <audio/source/IAudioSource.h>
#include <ui/audio/VolumeController.h>

/**
 * @brief Central audio engine.
 *
 * Responsibilities:
 *  - Mix background music and sound effects (SFX)
 *  - Apply global volume
 *  - Apply fade in / fade out
 *  - Apply automatic ducking when SFX are active
 *  - Produce PCM16 mono samples
 *
 * AudioEngine does NOT:
 *  - Access hardware (I2S, DAC, etc.)
 *  - Access storage (SD, files, WAV parsing)
 *  - Manage UI or inputs
 *
 * Threading:
 *  - render() must be called from a single audio task
 *  - AudioEngine is NOT thread-safe
 */
class AudioEngine {
public:
  // ───────────────────────────────────────────
  // Construction
  // ───────────────────────────────────────────

  /**
   * @param sampleRate Output sample rate in Hz
   */
  explicit AudioEngine(uint32_t sampleRate);

  // Non copyable
  AudioEngine(const AudioEngine&) = delete;
  AudioEngine& operator=(const AudioEngine&) = delete;

  // ───────────────────────────────────────────
  // Configuration
  // ───────────────────────────────────────────

  /**
   * @brief Set the background music source.
   *
   * Ownership is NOT transferred.
   * The caller must keep the source alive.
   */
  void setMusic(IAudioSource* music);

  /**
   * @brief Attach a global volume controller.
   *
   * Ownership is NOT transferred.
   */
  void setVolumeController(VolumeController* volume);

  /**
   * @brief Output sample rate.
   */
  uint32_t sampleRate() const;

  // ───────────────────────────────────────────
  // Playback control
  // ───────────────────────────────────────────

  /**
   * @brief Play a sound effect.
   *
   * Ownership IS transferred to the AudioEngine.
   * The engine will delete the source when finished.
   */
  void playSfx(IAudioSource* sfx);

  /**
   * @brief Fade in the global output.
   *
   * @param durationMs Fade duration in milliseconds
   */
  void fadeIn(uint32_t durationMs);

  /**
   * @brief Fade out the global output.
   *
   * @param durationMs Fade duration in milliseconds
   */
  void fadeOut(uint32_t durationMs);

  // ───────────────────────────────────────────
  // Audio processing
  // ───────────────────────────────────────────

  /**
   * @brief Render mixed audio samples.
   *
   * @param outSamples Output buffer (PCM16 mono)
   * @param maxSamples Maximum number of samples
   * @return Number of samples written
   */
  size_t render(int16_t* outSamples, size_t maxSamples);

private:
  // ───────────────────────────────────────────
  // Core configuration
  // ───────────────────────────────────────────
  uint32_t _sampleRate;

  // ───────────────────────────────────────────
  // Audio sources
  // ───────────────────────────────────────────
  IAudioSource* _music = nullptr;             // non-owned
  std::vector<IAudioSource*> _sfx;             // owned

  // ───────────────────────────────────────────
  // Volume & gain
  // ───────────────────────────────────────────
  VolumeController* _volume = nullptr;         // non-owned

  float _fadeGain = 1.0f;                      // 0..1
  float _fadeStep = 0.0f;                      // delta per sample

  // ───────────────────────────────────────────
  // Ducking
  // ───────────────────────────────────────────
  static constexpr float DUCK_GAIN = 0.4f;
};
