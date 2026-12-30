#include "glitch/ps/PSConstants.h"
#include "game/FlashManager.h"
#include "game/UIHint.h"

namespace {

const char *HintButtons[16] = {
    "hint_up",
    "hint_down",
    "hint_left",
    "hint_right",
    "hint_primary",
    "hint_slomo",
    "hint_sprint",
    "hint_pad",
    "success_up",
    "success_left",
    "hint_slomo_drag",
    "hint_look",
    "hint_arrows1",
    "hint_arrows2",
    "hint_crouch",
    "hint_reload",
};

}

void UIHint::ShowUIHint(int index, bool visible)
{
    FlashManager::GetInstance()->SetVisible(HintButtons[index], visible, false);
}

UIHint::UIHint()
{
    HideAll();
}

void UIHint::HideAll()
{
    for (int i = 0; i < 16; ++i)
        FlashManager::GetInstance()->SetVisible(HintButtons[i], false, false);
}

UIHint::~UIHint()
{
}
