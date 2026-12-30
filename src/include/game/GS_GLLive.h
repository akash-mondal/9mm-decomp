#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/gxGameState.h"

// size 0x14
struct GS_GLLive : gxGameState {
    virtual ~GS_GLLive(); // slot +0x00 0x17d99a
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x17db1c
    virtual int Create(); // slot +0x0C 0x17d91a
    virtual void Release(); // slot +0x10 0x17d7d4
    virtual void Update(); // slot +0x14 0x17d8a6
    virtual void Render(); // slot +0x18 0x17d7da
    virtual void Resume(); // slot +0x20 0x17d7ce

    GS_GLLive(bool); // 0x17daea

    bool m_unk_10; // +0x10
    bool m_unk_11; // +0x11
};
SIZE_IS(GS_GLLive, 0x14);
AT(GS_GLLive, m_unk_10, 0x10);
AT(GS_GLLive, m_unk_11, 0x11);
