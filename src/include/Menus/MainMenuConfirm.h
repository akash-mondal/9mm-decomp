#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xE8
struct MainMenuConfirm : MenuState {
    virtual ~MainMenuConfirm(); // slot +0x00 0x4a366
    virtual void GotFocus(); // slot +0x14 0x49f2e
    virtual void LostFocus(); // slot +0x18 0x49e2e
    virtual void Update(); // slot +0x1C 0x4efec
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x483cc
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x4e224
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x4dfde
    virtual void FocusUpperControl(); // slot +0x58 0x483d4
    virtual void FocusLowerControl(); // slot +0x5C 0x483da
    virtual void FocusRightControl(); // slot +0x60 0x483e0
    virtual void FocusLeftControl(); // slot +0x64 0x483ea

    MainMenuConfirm(); // 0x4a84e
    void SetConfirmActionType(int); // 0x487c0
    void ShowConfirmText(); // 0x48954
    void DetermineAndDoPropperAction(int); // 0x4bd16

    int m_unk_C4; // +0xC4
    bool m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    FlashButton *m_unk_D0; // +0xD0
    FlashButton *m_unk_D4; // +0xD4
    FlashButton *m_unk_D8; // +0xD8
    FlashButton *m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    bool m_unk_E4; // +0xE4
};
}
SIZE_IS(Menus::MainMenuConfirm, 0xE8);
AT(Menus::MainMenuConfirm, m_unk_C4, 0xC4);
AT(Menus::MainMenuConfirm, m_unk_D4, 0xD4);
AT(Menus::MainMenuConfirm, m_unk_E4, 0xE4);
