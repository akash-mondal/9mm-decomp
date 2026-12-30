#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct IgmUnlockSmgsMenu : MenuState {
    virtual ~IgmUnlockSmgsMenu(); // slot +0x00 0x18352c
    virtual void GotFocus(); // slot +0x14 0x18e93a
    virtual void LostFocus(); // slot +0x18 0x1853fc
    virtual void Update(); // slot +0x1C 0x18e8e6
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x182b68
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x18ed34
    virtual void FocusUpperControl(); // slot +0x58 0x1840ae
    virtual void FocusLowerControl(); // slot +0x5C 0x184004
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x18490c

    IgmUnlockSmgsMenu(); // 0x19ad8e
    void ShowMoney(); // 0x185cc8
    void SetItemTexts(); // 0x18dcfa
    void UpdateButtonPositions(); // 0x18e74a
    void ShowConfirmDialog(int); // 0x18eb58
    void InitButtons(); // 0x19aa80

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
};
}
SIZE_IS(Menus::IgmUnlockSmgsMenu, 0xD0);
AT(Menus::IgmUnlockSmgsMenu, m_unk_C1, 0xC1);
AT(Menus::IgmUnlockSmgsMenu, m_unk_CC, 0xCC);
