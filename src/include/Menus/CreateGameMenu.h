#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xF0
struct CreateGameMenu : MenuState {
    virtual ~CreateGameMenu(); // slot +0x00 0x13b8fe
    virtual void GotFocus(); // slot +0x14 0x13e4bc
    virtual void LostFocus(); // slot +0x18 0x13b846
    virtual void Update(); // slot +0x1C 0x13f82a
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x13b6b8
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x13e86a
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x13bbd8
    virtual void FocusUpperControl(); // slot +0x58 0x13bac4
    virtual void FocusLowerControl(); // slot +0x5C 0x13ba2c
    virtual void FocusRightControl(); // slot +0x60 0x13b996
    virtual void FocusLeftControl(); // slot +0x64 0x13b6c2
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x13b91e

    CreateGameMenu(); // 0x13c65e
    void SetEnabledOtherObjects(int, bool); // 0x13b6d0
    void SetLevelNameField(int); // 0x13bb50
    void SetDefaults(); // 0x13df88
    void UpdateInternalState(); // 0x13f2c6

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    FlashCharacter *m_unk_D4; // +0xD4
    int m_unk_D8; // +0xD8
    int m_unk_DC; // +0xDC
    bool m_unk_E0; // +0xE0
    FlashMultiTextButton *m_flashMultiTextButton; // +0xE4
    FlashCharacter *m_unk_E8; // +0xE8
    FlashCharacter *m_unk_EC; // +0xEC
};
}
SIZE_IS(Menus::CreateGameMenu, 0xF0);
AT(Menus::CreateGameMenu, m_unk_C1, 0xC1);
AT(Menus::CreateGameMenu, m_unk_D8, 0xD8);
AT(Menus::CreateGameMenu, m_unk_EC, 0xEC);
