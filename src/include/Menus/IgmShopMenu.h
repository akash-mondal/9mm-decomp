#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct IgmShopMenu : MenuState {
    virtual ~IgmShopMenu(); // slot +0x00 0x18368a
    virtual void GotFocus(); // slot +0x14 0x186d1a
    virtual void LostFocus(); // slot +0x18 0x1855e4
    virtual void Update(); // slot +0x1C 0x1832cc
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b36
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x187290

    IgmShopMenu(); // 0x185ea8
    void ShowMoney(); // 0x185c28
};
}
SIZE_IS(Menus::IgmShopMenu, 0xC4);
