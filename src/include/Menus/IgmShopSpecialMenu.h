#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct IgmShopSpecialMenu : MenuState {
    virtual ~IgmShopSpecialMenu(); // slot +0x00 0x183342
    virtual void GotFocus(); // slot +0x14 0x19323e
    virtual void LostFocus(); // slot +0x18 0x185186
    virtual void Update(); // slot +0x1C 0x1931ea
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182bae
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x19363e
    virtual void FocusUpperControl(); // slot +0x58 0x18392e
    virtual void FocusLowerControl(); // slot +0x5C 0x183884
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x184e20

    IgmShopSpecialMenu(); // 0x199516
    void ShowMoney(); // 0x1856de
    void SetItemTexts(); // 0x192844
    void UpdateButtonPositions(); // 0x19304e
    void ShowConfirmDialog(int); // 0x19345c
    void InitButtons(); // 0x19920e

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::IgmShopSpecialMenu, 0xD0);
AT(Menus::IgmShopSpecialMenu, m_unk_C1, 0xC1);
AT(Menus::IgmShopSpecialMenu, m_unk_CC, 0xCC);
