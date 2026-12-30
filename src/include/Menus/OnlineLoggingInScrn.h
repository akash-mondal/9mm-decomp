#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xCC
struct OnlineLoggingInScrn : MenuState {
    virtual ~OnlineLoggingInScrn(); // slot +0x00 0x1a33e8
    virtual void GotFocus(); // slot +0x14 0x1a34f2
    virtual void LostFocus(); // slot +0x18 0x1a338c
    virtual void Update(); // slot +0x1C 0x1a49e0
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0x1a336c
    virtual void HandleEvent(const SEventInfo &); // slot +0x40 0x1a360c

    OnlineLoggingInScrn(); // 0x1a3408
    void UpdateInternalState(); // 0x1a3888

    unsigned int m_unk_C4; // +0xC4
    int m_unk_C8; // +0xC8
};
}
SIZE_IS(Menus::OnlineLoggingInScrn, 0xCC);
AT(Menus::OnlineLoggingInScrn, m_unk_C4, 0xC4);
AT(Menus::OnlineLoggingInScrn, m_unk_C8, 0xC8);
