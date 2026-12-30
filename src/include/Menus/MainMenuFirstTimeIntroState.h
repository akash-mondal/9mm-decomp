#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct MainMenuFirstTimeIntroState : MenuState {
    virtual ~MainMenuFirstTimeIntroState(); // slot +0x00 0x1ab5a2
    virtual void GotFocus(); // slot +0x14 0x1abfc4
    virtual void LostFocus(); // slot +0x18 0x1ab500
    virtual void Update(); // slot +0x1C 0x1aba42
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1ab46a
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1ab472

    MainMenuFirstTimeIntroState(); // 0x1ab95c

    bool m_unk_C1; // +0xC1
};
}
SIZE_IS(Menus::MainMenuFirstTimeIntroState, 0xC4);
AT(Menus::MainMenuFirstTimeIntroState, m_unk_C1, 0xC1);
