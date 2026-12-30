#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct IgmShopExtendedMagsMenu : MenuState {
    virtual ~IgmShopExtendedMagsMenu(); // slot +0x00 0x1832fc
    virtual void GotFocus(); // slot +0x14 0x189eae
    virtual void LostFocus(); // slot +0x18 0x18512c
    virtual void Update(); // slot +0x1C 0x189e5a
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182bb8
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x191cba
    virtual void FocusUpperControl(); // slot +0x58 0x1837ee
    virtual void FocusLowerControl(); // slot +0x5C 0x183744
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x184d1c

    IgmShopExtendedMagsMenu(); // 0x199104
    void ShowMoney(); // 0x18563e
    void SetItemTexts(); // 0x1894f8
    void UpdateButtonPositions(); // 0x189cbe
    void ShowConfirmDialog(int); // 0x191ade
    void InitButtons(); // 0x198df6

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::IgmShopExtendedMagsMenu, 0xD0);
AT(Menus::IgmShopExtendedMagsMenu, m_unk_C1, 0xC1);
AT(Menus::IgmShopExtendedMagsMenu, m_unk_CC, 0xCC);
