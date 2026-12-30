#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/gxGameState.h"

// size 0x10
struct GS_InGameMenuFlash : gxGameState {
    virtual ~GS_InGameMenuFlash(); // slot +0x00 0x17ddca
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x17e118
    virtual int Create(); // slot +0x0C 0x17df78
    virtual void Release(); // slot +0x10 0x17de60
    virtual void Update(); // slot +0x14 0x17ddea
    virtual void Render(); // slot +0x18 0x17dd80
    virtual void Pause(); // slot +0x1C 0x17dd74
    virtual void Resume(); // slot +0x20 0x17dd7a

    GS_InGameMenuFlash(); // 0x17e0fa
};
SIZE_IS(GS_InGameMenuFlash, 0x10);
