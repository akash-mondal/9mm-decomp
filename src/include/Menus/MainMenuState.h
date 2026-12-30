#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xF8
struct MainMenuState : MenuState {
    virtual ~MainMenuState(); // slot +0x00 0x4a416
    virtual void GotFocus(); // slot +0x14 0x4d088
    virtual void LostFocus(); // slot +0x18 0x49a16
    virtual void Update(); // slot +0x1C 0x4b9d8
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x483bc
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x4c836
    virtual void FocusUpperControl(); // slot +0x58 0x4c710
    virtual void FocusLowerControl(); // slot +0x5C 0x4c5e6
    virtual void FocusRightControl(); // slot +0x60 0x4c4f0
    virtual void FocusLeftControl(); // slot +0x64 0x4c3ee
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x4d4d6

    MainMenuState(); // 0x4ae68

    bool m_unk_C1; // +0xC1
    bool m_unk_C2; // +0xC2
    bool m_unk_C3; // +0xC3
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC[6]; // +0xCC
    int m_unk_E4[5]; // +0xE4
};
}
SIZE_IS(Menus::MainMenuState, 0xF8);
AT(Menus::MainMenuState, m_unk_C1, 0xC1);
AT(Menus::MainMenuState, m_unk_C4, 0xC4);
AT(Menus::MainMenuState, m_unk_E4, 0xE4);
