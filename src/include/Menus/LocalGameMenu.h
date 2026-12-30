#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xC4
struct LocalGameMenu : MenuState {
    virtual ~LocalGameMenu(); // slot +0x00 0x142252
    virtual void GotFocus(); // slot +0x14 0x1424e6
    virtual void LostFocus(); // slot +0x18 0x1421da
    virtual void Update(); // slot +0x1C 0x142468
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1420c2
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x142600

    LocalGameMenu(); // 0x142272
    void ShowTexts(bool); // 0x1420cc

    bool m_unk_C1; // +0xC1
    bool m_unk_C2; // +0xC2
};
}
SIZE_IS(Menus::LocalGameMenu, 0xC4);
AT(Menus::LocalGameMenu, m_unk_C1, 0xC1);
AT(Menus::LocalGameMenu, m_unk_C2, 0xC2);
