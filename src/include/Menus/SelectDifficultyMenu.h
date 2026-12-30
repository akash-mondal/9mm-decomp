#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xE0
struct SelectDifficultyMenu : MenuState {
    virtual ~SelectDifficultyMenu(); // slot +0x00 0x4a320
    virtual void GotFocus(); // slot +0x14 0x4b7c2
    virtual void LostFocus(); // slot +0x18 0x49dd4
    virtual void Update(); // slot +0x1C 0x490c8
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x483f4
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x4dc4e

    SelectDifficultyMenu(); // 0x4a586
    void StartNewGame(int); // 0x4b57c

    FlashButton *m_unk_C4; // +0xC4
    FlashButton *m_unk_C8; // +0xC8
    FlashButton *m_unk_CC; // +0xCC
    FlashButton *m_unk_D0; // +0xD0
    FlashCharacter *m_unk_D4; // +0xD4
    FlashCharacter *m_unk_D8; // +0xD8
    FlashButton *m_unk_DC; // +0xDC
};
}
SIZE_IS(Menus::SelectDifficultyMenu, 0xE0);
AT(Menus::SelectDifficultyMenu, m_unk_C4, 0xC4);
AT(Menus::SelectDifficultyMenu, m_unk_D0, 0xD0);
AT(Menus::SelectDifficultyMenu, m_unk_DC, 0xDC);
