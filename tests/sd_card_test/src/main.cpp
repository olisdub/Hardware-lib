#include <Arduino.h>
#include <SPI.h>

#include "storage/sd/SdCard.h"
#include "storage/sd/SdFile.h"

// ─────────────────────────────────────────────
// Hardware configuration
// ─────────────────────────────────────────────
static constexpr uint8_t SD_CS_PIN = D10; // GPIO10
static constexpr uint8_t SPI_SCK   = D4;  // GPIO6
static constexpr uint8_t SPI_MISO  = D0;  // GPIO2
static constexpr uint8_t SPI_MOSI  = D5;  // GPIO7

// ─────────────────────────────────────────────
// SD driver
// ─────────────────────────────────────────────
SdCard<SD_CS_PIN> sd;

// ─────────────────────────────────────────────
// Timing
// ─────────────────────────────────────────────
static constexpr uint32_t TEST_PERIOD_MS  = 3000;
static constexpr uint32_t RETRY_PERIOD_MS = 3000;

uint32_t lastTestMs  = 0;
uint32_t lastRetryMs = 0;

// ─────────────────────────────────────────────
// Setup
// ─────────────────────────────────────────────
void setup() {
  Serial.begin(115200);

  // Laisse le temps au port série d’être prêt
  delay(1000);

  Serial.println();
  Serial.println("[SD TEST] Boot");

  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, SD_CS_PIN);

  if (!sd.begin()) {
    Serial.println("[SD TEST] ❌ SD init failed");
  } else {
    Serial.println("[SD TEST] ✅ SD init OK");
  }
}

void loop() {
    const uint32_t now = millis();

    // Retry SD init if not ready
    if (!sd.isReady() && (now - lastRetryMs >= RETRY_PERIOD_MS)) {
    lastRetryMs = now;

    Serial.println();
    Serial.println("[SD TEST] Retrying SD init...");

    // Re-apply SPI pins (safe) and retry SD.begin
    SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, SD_CS_PIN);

    if (sd.begin()) {
        Serial.println("[SD TEST] ✅ SD init OK after retry");
    } else {
        Serial.println("[SD TEST] ❌ SD init still failing");
    }
    }

    if (now - lastTestMs < TEST_PERIOD_MS) return;
    lastTestMs = now;

    Serial.println();
    Serial.println("[SD TEST] Running periodic test");

    Serial.println("[SD TEST] Listing root directory:");

    File root = SD.open("/");
    File entry = root.openNextFile();

    while (entry) {
        Serial.print("  ");
        Serial.print(entry.name());
        Serial.print("  (");
        Serial.print(entry.size());
        Serial.println(" bytes)");
        entry = root.openNextFile();
    }

    if (!sd.isReady()) {
        Serial.println("[SD TEST] ❌ SD not ready");
        Serial.print("[SD TEST] SPI pins: SCK=");
        Serial.print(SPI_SCK);
        Serial.print(" MISO=");
        Serial.print(SPI_MISO);
        Serial.print(" MOSI=");
        Serial.print(SPI_MOSI);
        Serial.print(" CS=");
        Serial.println(SD_CS_PIN);
        return;
    }

    Serial.print("[SD TEST] Card size (MB): ");
    Serial.println(sd.cardSizeBytes() / (1024 * 1024));

    SdFile file = sd.openFile("/test.txt");
    if (!file.isOpen()) {
        Serial.println("[SD TEST] ⚠️ /test.txt not found");
        return;
    }

    Serial.println("[SD TEST] /test.txt content:");
    uint8_t buffer[64];
    while (true) {
        size_t n = file.read(buffer, sizeof(buffer));
        if (n == 0) break;
        Serial.write(buffer, n);
    }
    Serial.println();
    Serial.println("[SD TEST] Test done");
}