#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD0
struct OnlineConnectToServer : MenuState {
    virtual ~OnlineConnectToServer(); // slot +0x00 0x163b5c
    virtual void GotFocus(); // slot +0x14 0x163a8a
    virtual void LostFocus(); // slot +0x18 0x163a54
    virtual void Update(); // slot +0x1C 0x165b90
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x163a34
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x163c74

    OnlineConnectToServer(); // 0x163b7c
    void HandleIncomingMessages(); // 0x163e7a
    void UpdateInternalState(); // 0x164670

    unsigned int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
    bool m_unk_CC; // +0xCC
    bool m_unk_CD; // +0xCD
};
}
SIZE_IS(Menus::OnlineConnectToServer, 0xD0);
AT(Menus::OnlineConnectToServer, m_unk_C4, 0xC4);
AT(Menus::OnlineConnectToServer, m_unk_CD, 0xCD);
