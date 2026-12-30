#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/gxGameState.h"

// size 0x14
struct GS_IGP : gxGameState {
    virtual ~GS_IGP(); // slot +0x00 0x17dc0e
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x17dd2e
    virtual int Create(); // slot +0x0C 0x17dc7e
    virtual void Release(); // slot +0x10 0x17dc2e
    virtual void Update(); // slot +0x14 0x17db74
    virtual void Render(); // slot +0x18 0x17db62
    virtual void Pause(); // slot +0x1C 0x17db68
    virtual void Resume(); // slot +0x20 0x17db6e

    GS_IGP(); // 0x17dd0c

    bool m_unk_10; // +0x10
};
SIZE_IS(GS_IGP, 0x14);
AT(GS_IGP, m_unk_10, 0x10);
