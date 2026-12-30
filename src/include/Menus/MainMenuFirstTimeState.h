#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct MainMenuFirstTimeState : MenuState {
    virtual ~MainMenuFirstTimeState(); // slot +0x00 0x1ab55c
    virtual void GotFocus(); // slot +0x14 0x1abb6c
    virtual void LostFocus(); // slot +0x18 0x1ab9da
    virtual void Update(); // slot +0x1C 0x1abaa4
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1ab4e2
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1ac150

    MainMenuFirstTimeState(); // 0x1ab5c2

    bool m_unk_C1; // +0xC1
    bool m_unk_C2; // +0xC2
};
}
SIZE_IS(Menus::MainMenuFirstTimeState, 0xC4);
AT(Menus::MainMenuFirstTimeState, m_unk_C1, 0xC1);
AT(Menus::MainMenuFirstTimeState, m_unk_C2, 0xC2);
