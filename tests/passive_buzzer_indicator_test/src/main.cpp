#include <Arduino.h>

#include <audio/PassiveBuzzer.h>
#include <audio/PassiveBuzzerIndicator.h>
#include <audio/SoundTheme.h>

#include <ui/UiIntent.h>

using namespace Hardware::Audio;
using CommonUI::UI::UiIntent;

// --------------------
// Hardware config
// --------------------
static constexpr uint8_t BUZZER_PIN     = D1;
static constexpr uint8_t BUZZER_CHANNEL = 0;

// --------------------
// Drivers & indicator
// --------------------
PassiveBuzzer<BUZZER_PIN, BUZZER_CHANNEL> buzzer;
PassiveBuzzerIndicator<BUZZER_PIN, BUZZER_CHANNEL> indicator(
    buzzer,
    STANDARD_THEME
);

// --------------------
// Test data
// --------------------
struct ThemeTest {
    const char* name;
    const SoundProfile* profile;
};

static constexpr ThemeTest THEMES[] = {
    { "STANDARD", &STANDARD_THEME },
    {"MELODIC_GUIDANCE_THEME", &MELODIC_GUIDANCE_THEME},
    { "RETRO_8BIT", &RETRO_8BIT_THEME },
    { "SCIFI", &SCIFI_THEME },
    { "MINIMAL", &MINIMAL_THEME }
};

static constexpr UiIntent INTENTS[] = {
    UiIntent::Activity,
    UiIntent::On,
    UiIntent::Warning,
    UiIntent::Error,
    UiIntent::Off
};

static constexpr size_t THEME_COUNT  = sizeof(THEMES) / sizeof(ThemeTest);
static constexpr size_t INTENT_COUNT = sizeof(INTENTS) / sizeof(UiIntent);

// --------------------
// Timing
// --------------------
static constexpr unsigned long STEP_DELAY_MS = 3000;

size_t themeIndex  = 0;
size_t intentIndex = 0;
unsigned long lastStepMs = 0;

// --------------------
// Arduino lifecycle
// --------------------
void setup() {
    Serial.begin(115200);
    delay(1500);

    Serial.println();
    Serial.println("==========================================");
    Serial.println(" PassiveBuzzerIndicator – Theme test ");
    Serial.println("==========================================");

    buzzer.begin();

    indicator.setProfile(*THEMES[themeIndex].profile);
    Serial.printf("\n[THEME] %s\n", THEMES[themeIndex].name);
}

void loop() {
    indicator.update();

    if (millis() - lastStepMs < STEP_DELAY_MS) return;
    lastStepMs = millis();

    // Apply current intent
    UiIntent intent = INTENTS[intentIndex];
    indicator.set(intent);

    Serial.printf("  UiIntent -> %d\n", static_cast<int>(intent));

    // Advance intent
    intentIndex++;

    if (intentIndex >= INTENT_COUNT) {
        intentIndex = 0;

        // Advance theme
        themeIndex = (themeIndex + 1) % THEME_COUNT;

        indicator.setProfile(*THEMES[themeIndex].profile);

        Serial.println();
        Serial.printf("[THEME] %s\n", THEMES[themeIndex].name);
    }
}
