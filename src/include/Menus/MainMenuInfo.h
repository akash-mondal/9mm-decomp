#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct MainMenuInfo : MenuState {
    virtual ~MainMenuInfo(); // slot +0x00 0x19e8bc
    virtual void GotFocus(); // slot +0x14 0x19ed98
    virtual void LostFocus(); // slot +0x18 0x19ed38
    virtual void Update(); // slot +0x1C 0x19eece
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x19e89e
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x19fb30
    virtual void FocusUpperControl(); // slot +0x58 0x19ec72
    virtual void FocusLowerControl(); // slot +0x5C 0x19ebf4

    MainMenuInfo(); // 0x19eee6
    void EnableCheats(); // 0x19f7ac
    void ProcessInputCheats(int); // 0x19f8a8

    std::vector<int> m_unk_C4; // +0xC4
};
}
SIZE_IS(Menus::MainMenuInfo, 0xD0);
AT(Menus::MainMenuInfo, m_unk_C4, 0xC4);
