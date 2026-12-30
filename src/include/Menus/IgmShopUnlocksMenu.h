#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD8
struct IgmShopUnlocksMenu : MenuState {
    virtual ~IgmShopUnlocksMenu(); // slot +0x00 0x1835fe
    virtual void GotFocus(); // slot +0x14 0x1866dc
    virtual void LostFocus(); // slot +0x18 0x18550a
    virtual void Update(); // slot +0x1C 0x18326e
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b4a
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1881c4

    IgmShopUnlocksMenu(); // 0x1868e2
    void ShowMoney(); // 0x1831ae

    char pad_C1[7]; // +0xC1
    bool m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    char pad_D0[4]; // +0xD0
    int m_unk_D4; // +0xD4
};
}
SIZE_IS(Menus::IgmShopUnlocksMenu, 0xD8);
AT(Menus::IgmShopUnlocksMenu, m_unk_C8, 0xC8);
AT(Menus::IgmShopUnlocksMenu, m_unk_D4, 0xD4);
