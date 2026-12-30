#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xF8
struct MpInGameMenu : MenuState {
    virtual ~MpInGameMenu(); // slot +0x00 0x15ca7c
    virtual void GotFocus(); // slot +0x14 0x15db54
    virtual void LostFocus(); // slot +0x18 0x15cacc
    virtual void Update(); // slot +0x1C 0x15d708
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x15ca0e
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x15cfb6

    MpInGameMenu(); // 0x15cc20

    FlashDeathMatchTable *m_flashDeathMatchTable; // +0xC4
    int m_unk_C8; // +0xC8
    bool m_unk_CC; // +0xCC
    bool m_unk_CD; // +0xCD
    FlashCharacter m_flashCharacter; // +0xD0
};
}
SIZE_IS(Menus::MpInGameMenu, 0xF8);
AT(Menus::MpInGameMenu, m_flashDeathMatchTable, 0xC4);
AT(Menus::MpInGameMenu, m_unk_CC, 0xCC);
AT(Menus::MpInGameMenu, m_flashCharacter, 0xD0);
