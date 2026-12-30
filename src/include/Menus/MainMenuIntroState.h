#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct MainMenuIntroState : MenuState {
    virtual ~MainMenuIntroState(); // slot +0x00 0x4a45c
    virtual void GotFocus(); // slot +0x14 0x4d1f6
    virtual void LostFocus(); // slot +0x18 0x49548
    virtual void Update(); // slot +0x1C 0x49a7e
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x48344
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x4834c

    MainMenuIntroState(); // 0x4b2f8

    bool m_unk_C1; // +0xC1
};
}
SIZE_IS(Menus::MainMenuIntroState, 0xC4);
AT(Menus::MainMenuIntroState, m_unk_C1, 0xC1);
