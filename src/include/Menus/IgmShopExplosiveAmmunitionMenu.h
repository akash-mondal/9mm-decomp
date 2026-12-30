#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct IgmShopExplosiveAmmunitionMenu : MenuState {
    virtual ~IgmShopExplosiveAmmunitionMenu(); // slot +0x00 0x1833ce
    virtual void GotFocus(); // slot +0x14 0x195ae6
    virtual void LostFocus(); // slot +0x18 0x18523a
    virtual void Update(); // slot +0x1C 0x184558
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b9a
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x195ee8
    virtual void FocusUpperControl(); // slot +0x58 0x183bae
    virtual void FocusLowerControl(); // slot +0x5C 0x183b04
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x185028

    IgmShopExplosiveAmmunitionMenu(); // 0x199d3a
    void UpdateButtonPositions(); // 0x182d3a
    void ShowMoney(); // 0x18581e
    void SetItemTexts(); // 0x19549c
    void ShowConfirmDialog(int); // 0x195d0c
    void InitButtons(); // 0x199a32

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::IgmShopExplosiveAmmunitionMenu, 0xD0);
AT(Menus::IgmShopExplosiveAmmunitionMenu, m_unk_C1, 0xC1);
AT(Menus::IgmShopExplosiveAmmunitionMenu, m_unk_CC, 0xCC);
