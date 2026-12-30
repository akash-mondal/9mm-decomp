#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct IgmUnlockShotgunsMenu : MenuState {
    virtual ~IgmUnlockShotgunsMenu(); // slot +0x00 0x183572
    virtual void GotFocus(); // slot +0x14 0x19023a
    virtual void LostFocus(); // slot +0x18 0x185456
    virtual void Update(); // slot +0x1C 0x1901e6
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b5e
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x190634
    virtual void FocusUpperControl(); // slot +0x58 0x1841ee
    virtual void FocusLowerControl(); // slot +0x5C 0x184144
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x184a10

    IgmUnlockShotgunsMenu(); // 0x19b1a0
    void ShowMoney(); // 0x185d68
    void SetItemTexts(); // 0x18f5ac
    void UpdateButtonPositions(); // 0x18fffc
    void ShowConfirmDialog(int); // 0x190458
    void InitButtons(); // 0x19ae98

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::IgmUnlockShotgunsMenu, 0xD0);
AT(Menus::IgmUnlockShotgunsMenu, m_unk_C1, 0xC1);
AT(Menus::IgmUnlockShotgunsMenu, m_unk_CC, 0xCC);
