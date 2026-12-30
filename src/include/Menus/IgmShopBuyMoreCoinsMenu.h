#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD8
struct IgmShopBuyMoreCoinsMenu : MenuState {
    virtual ~IgmShopBuyMoreCoinsMenu(); // slot +0x00 0x183644
    virtual void GotFocus(); // slot +0x14 0x18b4e4
    virtual void LostFocus(); // slot +0x18 0x185564
    virtual void Update(); // slot +0x1C 0x183278
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b40
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x188a94
    virtual void FocusUpperControl(); // slot +0x58 0x18446e
    virtual void FocusLowerControl(); // slot +0x5C 0x1843c4
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x184c18

    IgmShopBuyMoreCoinsMenu(); // 0x19b9bc
    void UpdateButtonPositions(); // 0x183032
    void ShowMoney(); // 0x185b3e
    void ShowUsername(); // 0x186c28
    void ShowConfirmDialog(int); // 0x1889a2
    void SetItemTexts(); // 0x18adba
    void InitButtons(); // 0x19b6c2

    char pad_C1[7]; // +0xC1
    bool m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
};
}
SIZE_IS(Menus::IgmShopBuyMoreCoinsMenu, 0xD8);
AT(Menus::IgmShopBuyMoreCoinsMenu, m_unk_C8, 0xC8);
AT(Menus::IgmShopBuyMoreCoinsMenu, m_unk_D4, 0xD4);
