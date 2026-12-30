#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEventRecv.h"
#include "game/MenuState.h"

namespace Menus {
// size 0xD8
struct DetectGamepad : MenuState, IEventRecv {
    virtual ~DetectGamepad(); // slot +0x00 0xa5d96
    virtual int GotFocus(); // slot +0x14 0xa65fa
    virtual void LostFocus(); // slot +0x18 0xa5f1e
    virtual int Update(); // slot +0x1C 0xa6992
    virtual bool Notify(const MenuWidget *, int); // slot +0x3C 0xa5d3c
    virtual int HandleEvent(const SEventInfo &); // slot +0x40 0xa5fe8
    virtual unsigned int onEvent(const IEvent *, const EventManager *); // slot +0x98 0xa6156

    DetectGamepad(int); // 0xa5dcc

    int m_unk_C8; // +0xC8
    FlashButton *m_flashButton; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
};
}
SIZE_IS(Menus::DetectGamepad, 0xD8);
AT(Menus::DetectGamepad, m_unk_C8, 0xC8);
AT(Menus::DetectGamepad, m_unk_D4, 0xD4);
