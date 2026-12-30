#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xCC
struct JoinGameMenuBT : MenuState {
    virtual ~JoinGameMenuBT(); // slot +0x00 0x1a9b7a
    virtual void GotFocus(); // slot +0x14 0x1a9c1a
    virtual void LostFocus(); // slot +0x18 0x1a9b10
    virtual void Update(); // slot +0x1C 0x1aa9c4
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1a9aec
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1a9af6

    JoinGameMenuBT(); // 0x1a9b9a
    void HandleIncomingMessage(); // 0x1a9d4e
    void UpdateInternalState(); // 0x1aa4c0

    int m_unk_C4; // +0xC4
    bool m_unk_C8; // +0xC8
    bool m_unk_C9; // +0xC9
};
}
SIZE_IS(Menus::JoinGameMenuBT, 0xCC);
AT(Menus::JoinGameMenuBT, m_unk_C4, 0xC4);
AT(Menus::JoinGameMenuBT, m_unk_C9, 0xC9);
