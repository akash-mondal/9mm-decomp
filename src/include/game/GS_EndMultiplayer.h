#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEventRecv.h"
#include "glitch/video/SColor.h"
#include "game/gxGameState.h"

// size 0x24
struct GS_EndMultiplayer : gxGameState, IEventRecv {
    virtual ~GS_EndMultiplayer(); // slot +0x00 0x282a6
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x28d62
    virtual int Create(); // slot +0x0C 0x28680
    virtual void Release(); // slot +0x10 0x2832c
    virtual void Update(); // slot +0x14 0x283fe
    virtual void Render(); // slot +0x18 0x281b6
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x28 0x281a4

    GS_EndMultiplayer(); // 0x282d6
    int GetTimer(); // 0x281aa

    glitch::video::SColor m_unk_14; // +0x14
    glitch::video::SColor m_unk_18; // +0x18
    int m_timer; // +0x1C
    bool m_unk_20; // +0x20
    bool m_unk_21; // +0x21
};
SIZE_IS(GS_EndMultiplayer, 0x24);
AT(GS_EndMultiplayer, m_unk_14, 0x14);
AT(GS_EndMultiplayer, m_timer, 0x1C);
AT(GS_EndMultiplayer, m_unk_21, 0x21);
