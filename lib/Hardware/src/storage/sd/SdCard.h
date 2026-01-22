#pragma once

#include <Arduino.h>
#include <SD.h>
#include "SdFile.h"

/**
 * @brief Generic SD card driver (SPI) for ESP32
 *
 * Responsibility:
 *  - Initialize SD card
 *  - Open files using FS API
 *  - Provide readiness status
 *
 * No knowledge of:
 *  - Audio
 *  - File format
 *  - Application logic
 */
template<uint8_t PIN_CS>
class SdCard {
public:
  bool begin() {
    if (!SD.begin(PIN_CS)) {
      _ready = false;
      return false;
    }

    _ready = (SD.cardType() != CARD_NONE);
    return _ready;
  }

  bool isReady() const {
    return _ready;
  }

  /**
   * @brief Open a file on SD card
   *
   * @param path File path (e.g. "/test.txt")
   * @param mode File mode ("r", "w", "a")
   * @param create Create file if not exists
   */
  File open(const char* path,
            const char* mode = FILE_READ,
            bool create = false) {
    if (!_ready) {
      return File();
    }
    return SD.open(path, mode, create);
  }

  uint64_t cardSizeBytes() const {
    if (!_ready) return 0;
    return SD.cardSize();
  }

  /**
 * @brief Open a file on the SD card and wrap it in an SdFile object.
 *
 * This function opens a file using the ESP32 FS API and returns a lightweight
 * RAII wrapper (`SdFile`) that automatically closes the file when destroyed.
 *
 * If the SD card is not ready or the file cannot be opened, an empty `SdFile`
 * is returned. The caller must check `SdFile::isOpen()` before using it.
 *
 * @param path   Absolute path of the file on the SD card (e.g. "/config.txt").
 * @param mode   File access mode:
 *               - FILE_READ  ("r")  : open for reading
 *               - FILE_WRITE ("w")  : open for writing (truncate)
 *               - FILE_APPEND("a")  : open for appending
 * @param create If true, create the file if it does not exist.
 *
 * @return SdFile RAII wrapper around the opened file.
 *         Returns an empty SdFile if the SD card is not ready or if the open
 *         operation fails.
 *
 * @note This function does not perform any file format validation.
 * @note No application or audio logic is handled here.
 */
SdFile openFile(const char* path,
                const char* mode = FILE_READ,
                bool create = false) {
  if (!_ready) {
    return SdFile{};
  }
  return SdFile{ SD.open(path, mode, create) };
}

private:
  bool _ready = false;
};
