#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x114
struct OnlineAdvancedMenu : MenuState {
    virtual ~OnlineAdvancedMenu(); // slot +0x00 0x1731e6
    virtual void GotFocus(); // slot +0x14 0x174fc8
    virtual void LostFocus(); // slot +0x18 0x173162
    virtual void Update(); // slot +0x1C 0x17325e
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x172a70
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x175292
    virtual void HandleKeyboardEvent(EvKeyboard *); // slot +0x4C 0x1732d6
    virtual void FocusUpperControl(); // slot +0x58 0x172a7a
    virtual void FocusLowerControl(); // slot +0x5C 0x172ac6
    virtual void FocusRightControl(); // slot +0x60 0x172b12
    virtual void FocusLeftControl(); // slot +0x64 0x172b8a
    virtual void HandleMouseMoveEvent(const SEventInfo &); // slot +0x84 0x173236

    OnlineAdvancedMenu(); // 0x173706
    void SetEnabledOtherObjects(int, bool); // 0x172c02
    void EnableGameCustomization(bool); // 0x172c66
    void ShowGameTypeIcons(int); // 0x172d70
    void ShowUnrankedGamesStr(bool); // 0x172e26
    void SetLevelNameField(int); // 0x172efa
    void ResetScreen(); // 0x172f8c
    void ShowTexts(); // 0x17303e
    void SetMultiplayerValues(); // 0x174790

    char pad_C1[7]; // +0xC1
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    bool m_unk_D0; // +0xD0
    FlashCharacter m_unk_D4; // +0xD4
    bool m_unk_FC; // +0xFC
    int m_unk_100; // +0x100
    int m_unk_104; // +0x104
    int m_unk_108; // +0x108
    int m_unk_10C; // +0x10C
    FlashCharacter *m_unk_110; // +0x110
};
}
SIZE_IS(Menus::OnlineAdvancedMenu, 0x114);
AT(Menus::OnlineAdvancedMenu, m_unk_C8, 0xC8);
AT(Menus::OnlineAdvancedMenu, m_unk_100, 0x100);
AT(Menus::OnlineAdvancedMenu, m_unk_110, 0x110);
