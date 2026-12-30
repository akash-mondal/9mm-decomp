#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x4E8
struct MainMenuControls : MenuState {
    virtual ~MainMenuControls(); // slot +0x00 0x17777a
    virtual void GotFocus(); // slot +0x14 0x178970
    virtual void LostFocus(); // slot +0x18 0x1776d8
    virtual void Update(); // slot +0x1C 0x177684
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x177666
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x177f10
    virtual void UpdateFocusedSlider(int, int, int); // slot +0x7C 0x177efa

    MainMenuControls(); // 0x1779fe
    void SetSensitivity(int, int); // 0x177e6e

    bool m_unk_C1; // +0xC1
    FlashSwitchButtonCopSt *m_unk_C4; // +0xC4
    FlashSwitchButtonCopSt *m_unk_C8; // +0xC8
    FlashSwitchButtonCopSt *m_unk_CC; // +0xCC
    FlashSwitchButtonCopSt *m_unk_D0; // +0xD0
    FlashButton *m_unk_D4; // +0xD4
    FlashButton *m_unk_D8; // +0xD8
    FlashSwitchButtonCopSt *m_unk_DC; // +0xDC
    FlashSliderCopSt *m_flashSliderCopSt; // +0xE0
    FlashButton *m_unk_E4; // +0xE4
    char m_unk_E8; // +0xE8
    char pad_E9[511]; // +0xE9
    char m_unk_2E8; // +0x2E8
    char pad_2E9[511]; // +0x2E9
};
}
SIZE_IS(Menus::MainMenuControls, 0x4E8);
AT(Menus::MainMenuControls, m_unk_C1, 0xC1);
AT(Menus::MainMenuControls, m_unk_D8, 0xD8);
AT(Menus::MainMenuControls, m_unk_2E8, 0x2E8);
