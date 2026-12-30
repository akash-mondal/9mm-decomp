#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x114
struct LanguageSelectMenu : MenuState {
    virtual ~LanguageSelectMenu(); // slot +0x00 0x17c666
    virtual void GotFocus(); // slot +0x14 0x17cc2c
    virtual void LostFocus(); // slot +0x18 0x17cfc4
    virtual void Update(); // slot +0x1C 0x17cdc8
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x17c444
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x17d04a
    virtual void FocusUpperControl(); // slot +0x58 0x17c522
    virtual void FocusLowerControl(); // slot +0x5C 0x17c44e
    virtual void FocusRightControl(); // slot +0x60 0x17c4a2
    virtual void FocusLeftControl(); // slot +0x64 0x17c4e2

    LanguageSelectMenu(); // 0x17c686
    void ShowHighlight(int); // 0x17c580

    bool m_unk_C1; // +0xC1
    bool m_unk_C2; // +0xC2
    bool m_unk_C3; // +0xC3
    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    int m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    int m_unk_D8; // +0xD8
    int m_unk_DC; // +0xDC
    int m_unk_E0; // +0xE0
    int m_unk_E4; // +0xE4
    int m_unk_E8; // +0xE8
    int m_unk_EC; // +0xEC
    int m_unk_F0; // +0xF0
    int m_unk_F4; // +0xF4
    int m_unk_F8; // +0xF8
    int m_unk_FC; // +0xFC
    int m_unk_100; // +0x100
    int m_unk_104; // +0x104
    int m_unk_108; // +0x108
    int m_unk_10C; // +0x10C
    int m_unk_110; // +0x110
};
}
SIZE_IS(Menus::LanguageSelectMenu, 0x114);
AT(Menus::LanguageSelectMenu, m_unk_C1, 0xC1);
AT(Menus::LanguageSelectMenu, m_unk_E4, 0xE4);
AT(Menus::LanguageSelectMenu, m_unk_110, 0x110);
