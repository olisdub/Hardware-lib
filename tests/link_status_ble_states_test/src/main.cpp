#include <Arduino.h>

#include <ui/IIndicator.h>
#include <ui/UiIntent.h>

#include <Link/BleState.h>
#include <Link/LinkState.h>
#include <Link/BleToLinkMapper.h>
#include <Link/LinkStatus.h>

using CommonUI::UI::UiIntent;
using CommonUI::Link::BleState;
using CommonUI::Link::LinkState;
using CommonUI::Link::LinkStatus;
using CommonUI::Link::mapBleToLinkState;

// =====================================================
// Fake indicator (test double)
// =====================================================
class FakeIndicator : public CommonUI::UI::IIndicator {
public:
    void set(UiIntent intent) override {
        last_ = intent;
        calls_++;
    }

    void reset() {
        calls_ = 0;
    }

    UiIntent last() const { return last_; }
    uint32_t calls() const { return calls_; }

private:
    UiIntent last_ = UiIntent::Off;
    uint32_t calls_ = 0;
};

// =====================================================
// Test case structure
// =====================================================
struct BleTestCase {
    BleState ble;
    UiIntent expected;
    const char* label;
};

// =====================================================
// Test cases table
// =====================================================
static const BleTestCase TESTS[] = {
    { BleState::BOOT,             UiIntent::Activity, "BOOT -> Activity" },
    { BleState::SCANNING,         UiIntent::Activity, "SCANNING -> Activity" },
    { BleState::CONNECTING,       UiIntent::Activity, "CONNECTING -> Activity" },
    { BleState::ADVERTISING,      UiIntent::Activity, "ADVERTISING -> Activity" },

    { BleState::CONNECTED,        UiIntent::On,       "CONNECTED -> On" },
    { BleState::CLIENT_CONNECTED, UiIntent::On,       "CLIENT_CONNECTED -> On" },

    { BleState::DISCONNECTED,     UiIntent::Warning,  "DISCONNECTED -> Warning" },
    { BleState::ERROR,            UiIntent::Error,    "ERROR -> Error" }
};

static constexpr size_t TEST_COUNT = sizeof(TESTS) / sizeof(TESTS[0]);

// =====================================================
// Globals
// =====================================================
FakeIndicator indicator;
LinkStatus linkStatus(indicator);

size_t currentTest = 0;
bool allPassed = true;
unsigned long lastStepMs = 0;

// =====================================================
// Arduino setup
// =====================================================
void setup() {
    Serial.begin(115200);
    delay(1500); // leave time for monitor to attach

    Serial.println();
    Serial.println("=======================================");
    Serial.println(" LinkStatus BLE states test (loop mode) ");
    Serial.println("=======================================");
}

// =====================================================
// Arduino loop
// =====================================================
void loop() {
    constexpr unsigned long STEP_DELAY_MS = 1500;

    if (millis() - lastStepMs < STEP_DELAY_MS) {
        return;
    }
    lastStepMs = millis();

    // All tests done → summary + restart
    if (currentTest >= TEST_COUNT) {
        Serial.println("---------------------------------------");
        if (allPassed) {
            Serial.println("[PASS] All BLE LinkStatus tests passed ✅");
        } else {
            Serial.println("[FAIL] Some BLE LinkStatus tests failed ❌");
        }
        Serial.println("---------------------------------------");
        Serial.println();

        // Restart test sequence
        currentTest = 0;
        allPassed = true;
        return;
    }

    // Run one test
    const BleTestCase& test = TESTS[currentTest];

    indicator.reset();

    LinkState linkState = mapBleToLinkState(test.ble);
    linkStatus.update(linkState);

    bool ok = (indicator.calls() == 1) &&
              (indicator.last() == test.expected);

    Serial.print("[TEST] ");
    Serial.print(test.label);
    Serial.print(" -> ");

    if (ok) {
        Serial.println("OK");
    } else {
        Serial.print("FAIL (got=");
        Serial.print((int)indicator.last());
        Serial.print(", expected=");
        Serial.print((int)test.expected);
        Serial.println(")");
        allPassed = false;
    }

    currentTest++;
}
