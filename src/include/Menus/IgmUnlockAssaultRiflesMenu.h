#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct IgmUnlockAssaultRiflesMenu : MenuState {
    virtual ~IgmUnlockAssaultRiflesMenu(); // slot +0x00 0x1834e6
    virtual void GotFocus(); // slot +0x14 0x18d07e
    virtual void LostFocus(); // slot +0x18 0x1853a2
    virtual void Update(); // slot +0x1C 0x18d02a
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b72
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x18d478
    virtual void FocusUpperControl(); // slot +0x58 0x183f6e
    virtual void FocusLowerControl(); // slot +0x5C 0x183ec4
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x184808

    IgmUnlockAssaultRiflesMenu(); // 0x19a976
    void ShowMoney(); // 0x185a9e
    void SetItemTexts(); // 0x18c43e
    void UpdateButtonPositions(); // 0x18ce8e
    void ShowConfirmDialog(int); // 0x18d29c
    void InitButtons(); // 0x19a66e

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::IgmUnlockAssaultRiflesMenu, 0xD0);
AT(Menus::IgmUnlockAssaultRiflesMenu, m_unk_C1, 0xC1);
AT(Menus::IgmUnlockAssaultRiflesMenu, m_unk_CC, 0xCC);
