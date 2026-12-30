#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct IgmDebugMenu : MenuState {
    virtual ~IgmDebugMenu(); // slot +0x00 0x54740
    virtual void GotFocus(); // slot +0x14 0x56eb4
    virtual void LostFocus(); // slot +0x18 0x56e34
    virtual void Update(); // slot +0x1C 0x546ac
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x54656
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x5a5b6

    IgmDebugMenu(); // 0x57916
};
}
SIZE_IS(Menus::IgmDebugMenu, 0xC4);
