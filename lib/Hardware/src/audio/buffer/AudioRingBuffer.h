#pragma once

#include <Arduino.h>
#include <stdint.h>

/**
 * @brief Simple lock-free-ish SPSC ring buffer for bytes.
 *
 * - Single producer thread (e.g. Arduino loop)
 * - Single consumer thread (e.g. FreeRTOS task)
 *
 * Not ISR-safe (by design for simplicity).
 */
template <size_t CAPACITY_BYTES>
class AudioRingBuffer {
public:
  AudioRingBuffer() = default;

  size_t capacity() const { return CAPACITY_BYTES; }

  size_t availableToRead() const {
    const size_t w = _write;
    const size_t r = _read;
    return (w >= r) ? (w - r) : (CAPACITY_BYTES - (r - w));
  }

  size_t availableToWrite() const {
    // Keep one byte empty to distinguish full/empty
    return (CAPACITY_BYTES - 1) - availableToRead();
  }

  void clear() {
    portENTER_CRITICAL(&_mux);
    _read = 0;
    _write = 0;
    portEXIT_CRITICAL(&_mux);
  }

  /**
   * @brief Push bytes into buffer.
   * @return number of bytes actually written (may be less if full)
   */
  size_t push(const uint8_t* data, size_t len) {
    if (len == 0 || data == nullptr) return 0;

    portENTER_CRITICAL(&_mux);
    size_t free = availableToWrite_nolock();
    size_t toWrite = (len <= free) ? len : free;

    for (size_t i = 0; i < toWrite; i++) {
      _buf[_write] = data[i];
      _write = (_write + 1) % CAPACITY_BYTES;
    }
    portEXIT_CRITICAL(&_mux);

    return toWrite;
  }

  /**
   * @brief Pop bytes from buffer.
   * @return number of bytes actually read (may be less if empty)
   */
  size_t pop(uint8_t* out, size_t len) {
    if (len == 0 || out == nullptr) return 0;

    portENTER_CRITICAL(&_mux);
    size_t avail = availableToRead_nolock();
    size_t toRead = (len <= avail) ? len : avail;

    for (size_t i = 0; i < toRead; i++) {
      out[i] = _buf[_read];
      _read = (_read + 1) % CAPACITY_BYTES;
    }
    portEXIT_CRITICAL(&_mux);

    return toRead;
  }

private:
  size_t availableToRead_nolock() const {
    const size_t w = _write;
    const size_t r = _read;
    return (w >= r) ? (w - r) : (CAPACITY_BYTES - (r - w));
  }

  size_t availableToWrite_nolock() const {
    return (CAPACITY_BYTES - 1) - availableToRead_nolock();
  }

  uint8_t _buf[CAPACITY_BYTES] = {};
  size_t _read = 0;
  size_t _write = 0;

  // ESP32 Arduino FreeRTOS critical section
  portMUX_TYPE _mux = portMUX_INITIALIZER_UNLOCKED;
};
