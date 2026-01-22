#pragma once
#include "CommonUI/UiIntent.h"
#include "../Animation/IAnimation.h"

namespace Hardware::UI::Themes {

class IUiTheme {
public:
  virtual ~IUiTheme() = default;
  virtual Animation::IAnimation* animationFor(CommonUI::UiIntent intent) = 0;
};

}
