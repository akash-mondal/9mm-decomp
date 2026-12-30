#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct OptionsMenu : MenuState {
    virtual ~OptionsMenu(); // slot +0x00 0x547cc
    virtual void GotFocus(); // slot +0x14 0x5c67e
    virtual void LostFocus(); // slot +0x18 0x561a8
    virtual void Update(); // slot +0x1C 0x546c0
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x54646
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x5a88a

    OptionsMenu(); // 0x5d926
};
}
SIZE_IS(Menus::OptionsMenu, 0xC4);
