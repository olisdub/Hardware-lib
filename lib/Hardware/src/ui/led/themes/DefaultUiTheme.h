#pragma once
#include "IUiTheme.h"

namespace Hardware::UI::Themes {

class DefaultUiTheme : public IUiTheme {
public:
  Animation::IAnimation* animationFor(CommonUI::UiIntent) override {
    return nullptr; // provisoire
  }
};

}
