#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/gxGameState.h"

// size 0x20
struct GS_Test : gxGameState {
    virtual ~GS_Test(); // slot +0x00 0x82fa
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x8db0
    virtual int Create(); // slot +0x0C 0x8ac8
    virtual void Release(); // slot +0x10 0x831a
    virtual void Update(); // slot +0x14 0x8378
    virtual void Render(); // slot +0x18 0x829e
    virtual void Pause(); // slot +0x1C 0x828c
    virtual void Resume(); // slot +0x20 0x8292

    GS_Test(); // 0x8356

    char pad_10[4]; // +0x10
    CLevel *m_level; // +0x14
    char pad_18[4]; // +0x18
    bool m_unk_1C; // +0x1C
};
SIZE_IS(GS_Test, 0x20);
AT(GS_Test, m_level, 0x14);
AT(GS_Test, m_unk_1C, 0x1C);
