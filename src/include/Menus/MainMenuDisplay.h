#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xEC
struct __attribute__((visibility("hidden"))) MainMenuDisplay : MenuState {
    virtual ~MainMenuDisplay(); // slot +0x00 0x9d752
    virtual void GotFocus(); // slot +0x14 0x9dde8
    virtual void LostFocus(); // slot +0x18 0x9d6b0
    virtual void Update(); // slot +0x1C 0x9dc7c
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x9d638
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x9eb02
    virtual void UpdateFocusedSlider(int, int, int); // slot +0x7C 0x9e9f0

    MainMenuDisplay(); // 0x9d96e
    void SetBrightness(int, int); // 0x9e5c2

    FlashSliderCopSt *m_flashSliderCopSt; // +0xC4
    FlashSwitchButtonCopSt *m_flashSwitchButtonCopSt; // +0xC8
    char pad_CC[4]; // +0xCC
    FlashButton *m_unk_D0; // +0xD0
    char pad_D4[8]; // +0xD4
    FlashMultilevelSlider *m_flashMultilevelSlider; // +0xDC
    FlashButton *m_unk_E0; // +0xE0
    bool m_unk_E4; // +0xE4
    bool m_unk_E5; // +0xE5
    int m_unk_E8; // +0xE8
};
}
SIZE_IS(Menus::MainMenuDisplay, 0xEC);
AT(Menus::MainMenuDisplay, m_flashSliderCopSt, 0xC4);
AT(Menus::MainMenuDisplay, m_unk_E0, 0xE0);
AT(Menus::MainMenuDisplay, m_unk_E8, 0xE8);
