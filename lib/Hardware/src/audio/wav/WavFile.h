#pragma once

#include <Arduino.h>
#include <storage/sd/SdFile.h>
#include <audio/source/IAudioSource.h>

class WavFile : public IAudioSource {
public:
  bool open(SdFile file) {
    _file = file;

    uint8_t header[44];
    if (_file.read(header, sizeof(header)) != sizeof(header)) {
      return false;
    }

    _channels   = header[22] | (header[23] << 8);
    _sampleRate = header[24] |
                  (header[25] << 8) |
                  (header[26] << 16) |
                  (header[27] << 24);

    _dataStart = 44;
    _dataSize  = _file.size() - _dataStart;
    _bytesRead = 0;

    _file.seek(_dataStart);
    return true;
  }

  bool isOpen() const {
    return _file.isOpen();
  }

  void close() {
    _file.close();
  }

  bool eof() const {
    return _bytesRead >= _dataSize;
  }

  uint32_t sampleRate() const { return _sampleRate; }

  // IAudioSource
  size_t read(int16_t* outSamples, size_t maxSamples) override {
    if (eof()) return 0;

    if (_channels == 1) {
      size_t bytesRequested = maxSamples * sizeof(int16_t);
      size_t bytesRemaining = _dataSize - _bytesRead;
      size_t toRead = min(bytesRequested, bytesRemaining);

      size_t n = _file.read(reinterpret_cast<uint8_t*>(outSamples), toRead);
      _bytesRead += n;
      return n / sizeof(int16_t);
    }

    static constexpr size_t TMP_FRAMES = 128;
    int16_t tmp[TMP_FRAMES * 2];

    size_t written = 0;

    while (written < maxSamples && !eof()) {
      size_t framesToRead = min(maxSamples - written, TMP_FRAMES);
      size_t bytesRequested = framesToRead * 2 * sizeof(int16_t);

      size_t bytesRemaining = _dataSize - _bytesRead;
      size_t toRead = min(bytesRequested, bytesRemaining);
      if (toRead == 0) break;

      size_t n = _file.read(reinterpret_cast<uint8_t*>(tmp), toRead);
      if (n == 0) break;

      size_t frames = n / (2 * sizeof(int16_t));
      _bytesRead += n;

      for (size_t i = 0; i < frames; i++) {
        int32_t l = tmp[i * 2];
        int32_t r = tmp[i * 2 + 1];
        outSamples[written + i] = (l + r) >> 1;
      }

      written += frames;
    }

    return written;
  }

private:
  SdFile _file;
  uint32_t _sampleRate = 0;
  uint16_t _channels   = 0;
  uint32_t _dataStart  = 0;
  uint32_t _dataSize   = 0;
  uint32_t _bytesRead  = 0;
};
