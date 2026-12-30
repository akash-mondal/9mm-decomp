#include "game/FlashManager.h"
#include "game/UIHint.h"

namespace {

extern const char *HintButtons[16];

}

UIHint::~UIHint()
{
}

__attribute__((noinline)) void UIHint::HideAll()
{
    FlashManager::GetInstance()->SetVisible(HintButtons[0], false, false);
    for (int index = 1; index < 16; ++index) {
        FlashManager::GetInstance()->SetVisible(HintButtons[index], false, false);
    }
}

UIHint::UIHint()
{
    UIHint::HideAll();
}

void UIHint::ShowUIHint(int index, bool visible)
{
    FlashManager::GetInstance()->SetVisible(HintButtons[index], visible, false);
}
