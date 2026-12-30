#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct IgmShopAmunitionMenu : MenuState {
    virtual ~IgmShopAmunitionMenu(); // slot +0x00 0x183414
    virtual void GotFocus(); // slot +0x14 0x197156
    virtual void LostFocus(); // slot +0x18 0x185294
    virtual void Update(); // slot +0x1C 0x1845ac
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b90
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x197558
    virtual void FocusUpperControl(); // slot +0x58 0x183cee
    virtual void FocusLowerControl(); // slot +0x5C 0x183c44
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x184600

    IgmShopAmunitionMenu(); // 0x19a14c
    void UpdateButtonPositions(); // 0x182eb6
    void ShowMoney(); // 0x1858be
    void SetItemTexts(); // 0x196bac
    void ShowConfirmDialog(int); // 0x19737c
    void InitButtons(); // 0x199e44

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::IgmShopAmunitionMenu, 0xD0);
AT(Menus::IgmShopAmunitionMenu, m_unk_C1, 0xC1);
AT(Menus::IgmShopAmunitionMenu, m_unk_CC, 0xCC);
