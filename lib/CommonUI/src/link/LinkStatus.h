#pragma once

#include "../ui/IIndicator.h"
#include "../ui/UiIntent.h"
#include "LinkState.h"

namespace CommonUI::Link {

/**
 * @brief Semantic link-to-UI mapping (transport-agnostic).
 * Input: LinkState
 * Output: UiIntent
 */
class LinkStatus {
public:
    explicit LinkStatus(CommonUI::UI::IIndicator& indicator)
        : indicator_(indicator) {}

    void update(LinkState state) {
        using CommonUI::UI::UiIntent;

        switch (state) {
            case LinkState::Booting:
            case LinkState::Searching:
            case LinkState::Connecting:
            case LinkState::Waiting:
                indicator_.set(UiIntent::Activity);
                break;

            case LinkState::Connected:
                indicator_.set(UiIntent::On);
                break;

            case LinkState::Disconnected:
                indicator_.set(UiIntent::Warning);
                break;

            case LinkState::Error:
                indicator_.set(UiIntent::Error);
                break;
        }
    }

private:
    CommonUI::UI::IIndicator& indicator_;
};

} // namespace CommonUI::Link
