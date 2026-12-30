#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct __attribute__((visibility("hidden"))) MultiplayerMenu : MenuState {
    virtual ~MultiplayerMenu(); // slot +0x00 0x142bb6
    virtual void GotFocus(); // slot +0x14 0x142df0
    virtual void LostFocus(); // slot +0x18 0x142b3a
    virtual void Update(); // slot +0x1C 0x142d72
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x142a10
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x142eb8

    MultiplayerMenu(); // 0x142bd6
    void ShowTexts(bool); // 0x142a1a

    bool m_unk_C1; // +0xC1
    bool m_unk_C2; // +0xC2
};
}
SIZE_IS(Menus::MultiplayerMenu, 0xC4);
AT(Menus::MultiplayerMenu, m_unk_C1, 0xC1);
AT(Menus::MultiplayerMenu, m_unk_C2, 0xC2);
