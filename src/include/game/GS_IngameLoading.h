#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEventRecv.h"
#include "game/gxGameState.h"

// size 0x28
struct GS_IngameLoading : gxGameState, IEventRecv {
    virtual ~GS_IngameLoading(); // slot +0x00 0x1b4956
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x1b538c
    virtual int Create(); // slot +0x0C 0x1b4b4c
    virtual void Release(); // slot +0x10 0x1b4aea
    virtual void Update(); // slot +0x14 0x1b4e88
    virtual void Render(); // slot +0x18 0x1b4986
    virtual void Resume(); // slot +0x20 0x1b48f6
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x28 0x1b4906

    GS_IngameLoading(bool); // 0x1b533c

    int m_unk_14; // +0x14
    CLevel *m_level; // +0x18
    bool m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    LoadingFX *m_loadingFX; // +0x24
};
SIZE_IS(GS_IngameLoading, 0x28);
AT(GS_IngameLoading, m_unk_14, 0x14);
AT(GS_IngameLoading, m_unk_1C, 0x1C);
AT(GS_IngameLoading, m_loadingFX, 0x24);
