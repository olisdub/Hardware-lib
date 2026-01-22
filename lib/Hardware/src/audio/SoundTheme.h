#pragma once

#include <cstddef>
#include <cstdint>

namespace Hardware::Audio {

/**
 * @struct Note
 * @brief Represents a single musical note for a passive buzzer.
 *
 * A note is defined by a frequency (in Hz) and a duration (in milliseconds).
 * A frequency of 0 represents silence.
 */
struct Note {
    uint16_t frequency;
    uint16_t durationMs;
};

/**
 * @struct SoundProfile
 * @brief Collection of melodic patterns associated with UI intentions.
 *
 * A SoundProfile defines how each UiIntent should be rendered audibly.
 * It is purely declarative and contains no logic or hardware interaction.
 */
struct SoundProfile {
    const Note* activity;
    size_t activityLen;

    const Note* on;
    size_t onLen;

    const Note* warning;
    size_t warningLen;

    const Note* error;
    size_t errorLen;
};

//
// =======================================================
// Built-in sound themes (copyright-safe, inspired styles)
// =======================================================
//

// -------------------------------------------------------
// Standard theme (balanced, neutral)
// -------------------------------------------------------
inline constexpr Note standardActivity[] = {
    {440, 150}, {0, 150}, {440, 150}
};

inline constexpr Note standardOn[] = {
    {523, 150}, {659, 200}
};

inline constexpr Note standardWarning[] = {
    {392, 200}, {0, 150}, {392, 200}
};

inline constexpr Note standardError[] = {
    {330, 200}, {262, 200}, {196, 300}
};

inline constexpr SoundProfile STANDARD_THEME = {
    standardActivity, sizeof(standardActivity) / sizeof(Note),
    standardOn,       sizeof(standardOn) / sizeof(Note),
    standardWarning,  sizeof(standardWarning) / sizeof(Note),
    standardError,    sizeof(standardError) / sizeof(Note)
};

// -------------------------------------------------------
// Melodic Guidance theme (high contrast, expressive)
// -------------------------------------------------------

// Activity: gentle wave (loop-friendly)
inline constexpr Note melodicActivity[] = {
    {523, 120},   // C5
    {587, 120},   // D5
    {659, 180},   // E5
    {587, 120},   // D5
    {523, 200},   // C5
};

// On: clear success fanfare (upward resolution)
inline constexpr Note melodicOn[] = {
    {523, 120},   // C5
    {659, 120},   // E5
    {784, 300},   // G5
};

// Warning: unstable oscillation (attention grabber)
inline constexpr Note melodicWarning[] = {
    {784, 120},   // G5
    {659, 120},   // E5
    {784, 120},   // G5
    {659, 200},   // E5
};

// Error: descending alarm + silence break
inline constexpr Note melodicError[] = {
    {659, 150},   // E5
    {523, 150},   // C5
    {392, 250},   // G4
    {0,   150},   // silence (rupture)
    {392, 400},   // final low warning
};

inline constexpr SoundProfile MELODIC_GUIDANCE_THEME = {
    melodicActivity, sizeof(melodicActivity) / sizeof(Note),
    melodicOn,       sizeof(melodicOn) / sizeof(Note),
    melodicWarning,  sizeof(melodicWarning) / sizeof(Note),
    melodicError,    sizeof(melodicError) / sizeof(Note)
};

// -------------------------------------------------------
// Retro 8-bit theme (playful, arcade-inspired)
// -------------------------------------------------------
inline constexpr Note retroActivity[] = {
    {523, 100}, {659, 100}, {523, 100}
};

inline constexpr Note retroOn[] = {
    {659, 120}, {784, 200}
};

inline constexpr Note retroWarning[] = {
    {392, 150}, {392, 150}
};

inline constexpr Note retroError[] = {
    {330, 150}, {294, 150}, {262, 300}
};

inline constexpr SoundProfile RETRO_8BIT_THEME = {
    retroActivity, sizeof(retroActivity) / sizeof(Note),
    retroOn,       sizeof(retroOn) / sizeof(Note),
    retroWarning,  sizeof(retroWarning) / sizeof(Note),
    retroError,    sizeof(retroError) / sizeof(Note)
};

// -------------------------------------------------------
// Sci-Fi theme (space / futuristic ambiance)
// -------------------------------------------------------
inline constexpr Note sciFiActivity[] = {
    {880, 100}, {0, 80}, {660, 120}
};

inline constexpr Note sciFiOn[] = {
    {784, 150}, {988, 200}
};

inline constexpr Note sciFiWarning[] = {
    {523, 100}, {0, 100}, {523, 100}
};

inline constexpr Note sciFiError[] = {
    {988, 120}, {784, 120}, {659, 300}
};

inline constexpr SoundProfile SCIFI_THEME = {
    sciFiActivity, sizeof(sciFiActivity) / sizeof(Note),
    sciFiOn,       sizeof(sciFiOn) / sizeof(Note),
    sciFiWarning,  sizeof(sciFiWarning) / sizeof(Note),
    sciFiError,    sizeof(sciFiError) / sizeof(Note)
};

// -------------------------------------------------------
// Minimal theme (very discreet, accessibility-friendly)
// -------------------------------------------------------
inline constexpr Note minimalActivity[] = {
    {880, 80}
};

inline constexpr Note minimalOn[] = {
    {1046, 100}
};

inline constexpr Note minimalWarning[] = {
    {784, 120}
};

inline constexpr Note minimalError[] = {
    {659, 200}
};

inline constexpr SoundProfile MINIMAL_THEME = {
    minimalActivity, 1,
    minimalOn,       1,
    minimalWarning,  1,
    minimalError,    1
};

} // namespace Hardware::Audio
