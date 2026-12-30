#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct InGameMenuState : MenuState {
    virtual ~InGameMenuState(); // slot +0x00 0x54812
    virtual void GotFocus(); // slot +0x14 0x56494
    virtual void LostFocus(); // slot +0x18 0x56352
    virtual void Update(); // slot +0x1C 0x5631a
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x545ce
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x60b32

    InGameMenuState(); // 0x57ce0
};
}
SIZE_IS(Menus::InGameMenuState, 0xC4);
