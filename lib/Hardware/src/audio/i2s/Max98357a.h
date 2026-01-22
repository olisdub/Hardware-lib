// ... includes existants
#include <Arduino.h>
#include <driver/i2s.h>

template<i2s_port_t PORT, uint8_t PIN_BCLK, uint8_t PIN_LRC, uint8_t PIN_DIN>
class Max98357a {
public:
  bool begin(uint32_t sampleRateHz) {
    i2s_config_t cfg = {};
    cfg.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
    cfg.sample_rate = sampleRateHz;
    cfg.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
    cfg.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT; // mono safe for tests
    cfg.communication_format = I2S_COMM_FORMAT_STAND_I2S;
    cfg.intr_alloc_flags = 0;
    cfg.dma_buf_count = 8;
    cfg.dma_buf_len = 256;
    cfg.use_apll = false;
    cfg.tx_desc_auto_clear = true;
    cfg.fixed_mclk = 0;

    i2s_pin_config_t pins = {};
    pins.bck_io_num = PIN_BCLK;
    pins.ws_io_num = PIN_LRC;
    pins.data_out_num = PIN_DIN;
    pins.data_in_num = I2S_PIN_NO_CHANGE;

    if (i2s_driver_install(PORT, &cfg, 0, nullptr) != ESP_OK) return false;
    if (i2s_set_pin(PORT, &pins) != ESP_OK) return false;

    i2s_zero_dma_buffer(PORT);

    _ready = true;
    return true;
  }

  bool isReady() const { return _ready; }

  /**
   * @brief Write PCM bytes to I2S.
   * @param timeoutMs Max time to wait for DMA space (ms). 0 = non-blocking.
   */
  size_t write(const uint8_t* data, size_t len, uint32_t timeoutMs = 0) {
    if (!_ready || data == nullptr || len == 0) return 0;

    size_t written = 0;
    TickType_t ticks = (timeoutMs == 0) ? 0 : pdMS_TO_TICKS(timeoutMs);

    esp_err_t err = i2s_write(PORT, data, len, &written, ticks);
    if (err != ESP_OK) return 0;

    return written;
  }

  void end() {
    if (_ready) {
      i2s_driver_uninstall(PORT);
      _ready = false;
    }
  }

private:
  bool _ready = false;
};
