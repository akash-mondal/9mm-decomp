#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD8
struct IgmDisplay : MenuState {
    virtual ~IgmDisplay(); // slot +0x00 0x9d70c
    virtual void GotFocus(); // slot +0x14 0x9e332
    virtual void LostFocus(); // slot +0x18 0x9dc22
    virtual void Update(); // slot +0x1C 0x9d64c
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x9d642
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x9e72c
    virtual void UpdateFocusedSlider(int, int, int); // slot +0x7C 0x9e69c

    IgmDisplay(); // 0x9d772
    void SetBrightness(int, int); // 0x9e20c

    FlashSliderCopSt *m_flashSliderCopSt; // +0xC4
    FlashSwitchButtonCopSt *m_flashSwitchButtonCopSt; // +0xC8
    FlashButton *m_flashButton; // +0xCC
    bool m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
};
}
SIZE_IS(Menus::IgmDisplay, 0xD8);
AT(Menus::IgmDisplay, m_flashSliderCopSt, 0xC4);
AT(Menus::IgmDisplay, m_flashButton, 0xCC);
AT(Menus::IgmDisplay, m_unk_D4, 0xD4);
