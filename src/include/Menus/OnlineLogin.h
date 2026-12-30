#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x124
struct OnlineLogin : MenuState {
    virtual ~OnlineLogin(); // slot +0x00 0x149b90
    virtual void GotFocus(); // slot +0x14 0x14a37a
    virtual void LostFocus(); // slot +0x18 0x14a084
    virtual void Update(); // slot +0x1C 0x14a212
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x149b70
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x14abe0

    OnlineLogin(); // 0x149c02
    void enmaskUserData(char *, char *); // 0x14a0ea
    void inputUserPassword(int); // 0x14a728

    int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    FlashCharacter m_unk_CC; // +0xCC
    FlashCharacter m_unk_F4; // +0xF4
    int m_unk_11C; // +0x11C
    bool m_unk_120; // +0x120
};
}
SIZE_IS(Menus::OnlineLogin, 0x124);
AT(Menus::OnlineLogin, m_unk_C4, 0xC4);
AT(Menus::OnlineLogin, m_unk_F4, 0xF4);
AT(Menus::OnlineLogin, m_unk_120, 0x120);
