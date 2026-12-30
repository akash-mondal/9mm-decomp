#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct IgmShopAmmoMenu : MenuState {
    virtual ~IgmShopAmmoMenu(); // slot +0x00 0x18345a
    virtual void GotFocus(); // slot +0x14 0x18630a
    virtual void LostFocus(); // slot +0x18 0x1852ee
    virtual void Update(); // slot +0x1C 0x183264
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b86
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x187b06

    IgmShopAmmoMenu(); // 0x186470
    void ShowMoney(); // 0x18595e
};
}
SIZE_IS(Menus::IgmShopAmmoMenu, 0xC4);
