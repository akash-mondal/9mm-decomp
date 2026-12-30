#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct IgmShopProtectionMenu : MenuState {
    virtual ~IgmShopProtectionMenu(); // slot +0x00 0x183388
    virtual void GotFocus(); // slot +0x14 0x194538
    virtual void LostFocus(); // slot +0x18 0x1851e0
    virtual void Update(); // slot +0x1C 0x184504
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182ba4
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x194930
    virtual void FocusUpperControl(); // slot +0x58 0x183a6e
    virtual void FocusLowerControl(); // slot +0x5C 0x1839c4
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x184f24

    IgmShopProtectionMenu(); // 0x199928
    void UpdateButtonPositions(); // 0x182bc2
    void ShowMoney(); // 0x18577e
    void SetItemTexts(); // 0x193ed4
    void ShowConfirmDialog(int); // 0x194756
    void InitButtons(); // 0x199620

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::IgmShopProtectionMenu, 0xD0);
AT(Menus::IgmShopProtectionMenu, m_unk_C1, 0xC1);
AT(Menus::IgmShopProtectionMenu, m_unk_CC, 0xCC);
