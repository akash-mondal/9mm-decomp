#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/MenuState.h"

namespace Menus {
// size 0x12C
struct MpChangeNick : MenuState {
    virtual ~MpChangeNick(); // slot +0x00 0x1aad6e
    virtual void GotFocus(); // slot +0x14 0x1ab02a
    virtual void LostFocus(); // slot +0x18 0x1ab2aa
    virtual void Update(); // slot +0x1C 0x1aaf88
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1aaa98
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1aac46

    MpChangeNick(); // 0x1aade0
    void inputNickName(int); // 0x1aaaa2

    FlashCharacter m_unk_C4; // +0xC4
    FlashCharacter m_unk_EC; // +0xEC
    char m_unk_114[20]; // +0x114
    glitch::video::E_ORIENTATION m_unk_128; // +0x128
};
}
SIZE_IS(Menus::MpChangeNick, 0x12C);
AT(Menus::MpChangeNick, m_unk_C4, 0xC4);
AT(Menus::MpChangeNick, m_unk_114, 0x114);
AT(Menus::MpChangeNick, m_unk_128, 0x128);
