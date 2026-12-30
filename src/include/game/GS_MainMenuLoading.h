#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEventRecv.h"
#include "game/gxGameState.h"

// size 0x2C
struct GS_MainMenuLoading : gxGameState, IEventRecv {
    virtual ~GS_MainMenuLoading(); // slot +0x00 0x1ca60e
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x1cac1a
    virtual int Create(); // slot +0x0C 0x1ca53a
    virtual void Release(); // slot +0x10 0x1ca576
    virtual void Update(); // slot +0x14 0x1ca694
    virtual void Render(); // slot +0x18 0x1ca498
    virtual void Resume(); // slot +0x20 0x1ca482
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x28 0x1ca492

    GS_MainMenuLoading(bool); // 0x1ca63e

    CLevel *m_level; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    bool m_unk_24; // +0x24
    LoadingFX *m_loadingFX; // +0x28
};
SIZE_IS(GS_MainMenuLoading, 0x2C);
AT(GS_MainMenuLoading, m_level, 0x14);
AT(GS_MainMenuLoading, m_unk_20, 0x20);
AT(GS_MainMenuLoading, m_loadingFX, 0x28);
