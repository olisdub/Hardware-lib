#pragma once

#include <Arduino.h>

template<typename AmpT, typename EngineT>
class AudioOutputTask {
public:
  AudioOutputTask(AmpT& amp, EngineT& engine)
  : _amp(amp), _engine(engine) {}

  void start(const char* name = "AudioOut") {
    xTaskCreatePinnedToCore(
      taskEntry,
      name,
      4096,
      this,
      2,
      &_task,
      0
    );
  }

private:
  static void taskEntry(void* arg) {
    static_cast<AudioOutputTask*>(arg)->run();
  }

  void run() {
    static constexpr size_t FRAMES = 256;
    int16_t buffer[FRAMES];

    while (true) {
      size_t frames = _engine.render(buffer, FRAMES);
      if (frames == 0) continue;

      // ⚠️ WRITE I2S BLOQUANT
      _amp.write(
        reinterpret_cast<const uint8_t*>(buffer),
        frames * sizeof(int16_t),
        20   // ms
      );
    }
  }

  AmpT& _amp;
  EngineT& _engine;
  TaskHandle_t _task = nullptr;
};
