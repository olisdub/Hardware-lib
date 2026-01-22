#include <Arduino.h>

// ----- CommonUI -----
#include <ui/UiIntent.h>
#include <ui/CompositeIndicator.h>

// ----- Hardware UI -----
#include <ui/StatusLed.h>
#include <ui/StatusLedIndicator.h>

// ----- Hardware Audio -----
#include <audio/PassiveBuzzer.h>
#include <audio/PassiveBuzzerIndicator.h>

using namespace CommonUI::UI;
using namespace Hardware::UI;
using namespace Hardware::Audio;

// --------------------
// Hardware configuration
// --------------------
static constexpr uint8_t STATUS_LED_PIN = D0;
static constexpr uint8_t BUZZER_PIN     = D1;
static constexpr uint8_t BUZZER_CHANNEL = 0;

// --------------------
// Drivers
// --------------------
StatusLed<STATUS_LED_PIN> statusLed;
PassiveBuzzer<BUZZER_PIN, BUZZER_CHANNEL> passiveBuzzer;

// --------------------
// Indicators
// --------------------
StatusLedIndicator<STATUS_LED_PIN> ledIndicator(statusLed);
PassiveBuzzerIndicator<BUZZER_PIN, BUZZER_CHANNEL> buzzerIndicator(passiveBuzzer);

// Composite indicator (LED + sound)
CompositeIndicator compositeIndicator(ledIndicator, buzzerIndicator);

// --------------------
// Test sequence
// --------------------
struct TestStep {
    UiIntent intent;
    const char* label;
};

static constexpr TestStep TEST_SEQUENCE[] = {
    { UiIntent::Activity, "Activity" },
    { UiIntent::On,       "On"       },
    { UiIntent::Warning,  "Warning"  },
    { UiIntent::Error,    "Error"    },
    { UiIntent::Off,      "Off"      }
};

static constexpr size_t TEST_SEQUENCE_LEN =
    sizeof(TEST_SEQUENCE) / sizeof(TestStep);

// --------------------
// Timing
// --------------------
static constexpr unsigned long STEP_DURATION_MS = 3000;

size_t currentStep = 0;
unsigned long lastStepMs = 0;

// --------------------
// Arduino lifecycle
// --------------------
void setup() {
    Serial.begin(115200);
    delay(1500);

    Serial.println();
    Serial.println("=======================================");
    Serial.println(" Composite LED + Passive Buzzer Test ");
    Serial.println("=======================================");

    statusLed.begin();
    passiveBuzzer.begin();

    // Start with first intent
    compositeIndicator.set(TEST_SEQUENCE[currentStep].intent);
    Serial.printf("[TEST] %s\n", TEST_SEQUENCE[currentStep].label);
}

void loop() {
    // Update time-based hardware
    statusLed.update();
    buzzerIndicator.update();

    // Advance test sequence
    if (millis() - lastStepMs >= STEP_DURATION_MS) {
        lastStepMs = millis();

        currentStep = (currentStep + 1) % TEST_SEQUENCE_LEN;

        compositeIndicator.set(TEST_SEQUENCE[currentStep].intent);
        Serial.printf("[TEST] %s\n", TEST_SEQUENCE[currentStep].label);
    }
}
