#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct IgmRestartMenu : MenuState {
    virtual ~IgmRestartMenu(); // slot +0x00 0x54786
    virtual void GotFocus(); // slot +0x14 0x57072
    virtual void LostFocus(); // slot +0x18 0x57018
    virtual void Update(); // slot +0x1C 0x546b6
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x5464e
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x5ed36

    IgmRestartMenu(); // 0x57b58
};
}
SIZE_IS(Menus::IgmRestartMenu, 0xC4);
