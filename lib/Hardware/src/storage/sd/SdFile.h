#pragma once

#include <Arduino.h>
#include <FS.h>

/**
 * @brief Lightweight RAII wrapper around fs::File
 *
 * Responsibility:
 *  - Lifetime management (auto-close)
 *  - Safe helpers for read/write
 *
 * No knowledge of:
 *  - SD card initialization
 *  - Audio
 *  - File format semantics
 */
class SdFile {
public:
  SdFile() = default;
  explicit SdFile(fs::File&& f) : _file(std::move(f)) {}

  bool isOpen() const {
    return _file;
  }

  size_t read(uint8_t* buf, size_t len) {
    return _file.read(buf, len);
  }

  size_t write(const uint8_t* buf, size_t len) {
    return _file.write(buf, len);
  }

  void close() {
    if (_file) _file.close();
  }

  // ───────────────────────────────────────────
  // ➕ Generic file primitives (needed by WAV)
  // ───────────────────────────────────────────

  /**
   * @brief Move file cursor.
   */
  bool seek(uint32_t pos) {
    return _file.seek(pos);
  }

  /**
   * @brief Current file cursor position.
   */
  uint32_t position() const {
    return _file.position();
  }

  /**
   * @brief File size in bytes.
   */
  uint32_t size() const {
    return _file.size();
  }

private:
  fs::File _file;
};
