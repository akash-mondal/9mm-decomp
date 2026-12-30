#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct IgmUnlockPistolsMenu : MenuState {
    virtual ~IgmUnlockPistolsMenu(); // slot +0x00 0x1835b8
    virtual void GotFocus(); // slot +0x14 0x1918c0
    virtual void LostFocus(); // slot +0x18 0x1854b0
    virtual void Update(); // slot +0x1C 0x18a2ce
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b54
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x18a4fe
    virtual void FocusUpperControl(); // slot +0x58 0x18432e
    virtual void FocusLowerControl(); // slot +0x5C 0x184284
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x184b14

    IgmUnlockPistolsMenu(); // 0x19b5b8
    void ShowMoney(); // 0x185e08
    void UpdateButtonPositions(); // 0x18a0d4
    void ShowConfirmDialog(int); // 0x18a322
    void SetItemTexts(); // 0x190e70
    void InitButtons(); // 0x19b2aa

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::IgmUnlockPistolsMenu, 0xD0);
AT(Menus::IgmUnlockPistolsMenu, m_unk_C1, 0xC1);
AT(Menus::IgmUnlockPistolsMenu, m_unk_CC, 0xCC);
