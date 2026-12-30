#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xDC
struct LeaderBoardMenu : MenuState {
    virtual ~LeaderBoardMenu(); // slot +0x00 0x14dfb6
    virtual void GotFocus(); // slot +0x14 0x14e006
    virtual void LostFocus(); // slot +0x18 0x14df32
    virtual void Update(); // slot +0x1C 0x14e938
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x14da3e
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x14e1de

    LeaderBoardMenu(); // 0x14e4c6
    void LocalizePage(); // 0x14da48

    bool m_unk_C1; // +0xC1
    int m_unk_C4; // +0xC4
    std::vector<FlashCharacter> m_unk_C8; // +0xC8
    FlashRankTable *m_flashRankTable; // +0xD4
    bool m_unk_D8; // +0xD8
};
}
SIZE_IS(Menus::LeaderBoardMenu, 0xDC);
AT(Menus::LeaderBoardMenu, m_unk_C1, 0xC1);
AT(Menus::LeaderBoardMenu, m_unk_C8, 0xC8);
AT(Menus::LeaderBoardMenu, m_unk_D8, 0xD8);
