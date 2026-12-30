#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct IgmCheatsMenu : MenuState {
    virtual ~IgmCheatsMenu(); // slot +0x00 0x546fa
    virtual void GotFocus(); // slot +0x14 0x55eb0
    virtual void LostFocus(); // slot +0x18 0x56010
    virtual void Update(); // slot +0x1C 0x546a2
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x5465e
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x5bf1e

    IgmCheatsMenu(); // 0x5987a
};
}
SIZE_IS(Menus::IgmCheatsMenu, 0xC4);
