#pragma once

#include <Arduino.h>

#include <ui/IIndicator.h>
#include <audio/PassiveBuzzer.h>
#include <audio/SoundTheme.h>

namespace Hardware::Audio {

template<uint8_t PIN, uint8_t CHANNEL>
class PassiveBuzzerIndicator : public CommonUI::UI::IIndicator {
public:
    PassiveBuzzerIndicator(
        PassiveBuzzer<PIN, CHANNEL>& buzzer,
        const SoundProfile& profile
    )
        : buzzer_(buzzer),
          profile_(&profile) {}

    void setProfile(const SoundProfile& profile) {
        profile_ = &profile;
    }

    void set(CommonUI::UI::UiIntent intent) override {
        if (!profile_) return;

        using CommonUI::UI::UiIntent;

        switch (intent) {
            case UiIntent::Off:
                stopSequence();
                buzzer_.stop();
                break;

            case UiIntent::Activity:
                startSequence(profile_->activity, profile_->activityLen);
                break;

            case UiIntent::On:
                startSequence(profile_->on, profile_->onLen);
                break;

            case UiIntent::Warning:
                startSequence(profile_->warning, profile_->warningLen);
                break;

            case UiIntent::Error:
                startSequence(profile_->error, profile_->errorLen);
                break;
        }
    }

    void update() {
        if (!activeSeq_) return;

        if (millis() >= noteEndMs_) {
            advanceNote();
        }
    }

private:
    void startSequence(const Note* seq, size_t len) {
        if (!seq || len == 0) return;

        activeSeq_ = seq;
        seqLen_    = len;
        seqIndex_  = 0;

        playCurrentNote();
    }

    void stopSequence() {
        activeSeq_ = nullptr;
        seqLen_ = 0;
        seqIndex_ = 0;
    }

    void advanceNote() {
        seqIndex_++;

        if (seqIndex_ >= seqLen_) {
            stopSequence();
            buzzer_.stop();
            return;
        }

        playCurrentNote();
    }

    void playCurrentNote() {
        const Note& note = activeSeq_[seqIndex_];

        noteEndMs_ = millis() + note.durationMs;

        if (note.frequency == 0) {
            buzzer_.stop();
        } else {
            buzzer_.playTone(note.frequency, note.durationMs);
        }
    }

private:
    PassiveBuzzer<PIN, CHANNEL>& buzzer_;
    const SoundProfile* profile_ = nullptr;

    const Note* activeSeq_ = nullptr;
    size_t seqLen_ = 0;
    size_t seqIndex_ = 0;

    unsigned long noteEndMs_ = 0;
};

} // namespace Hardware::Audio
