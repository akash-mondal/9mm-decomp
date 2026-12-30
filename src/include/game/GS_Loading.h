#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEventRecv.h"
#include "game/gxGameState.h"

// size 0x5C
struct GS_Loading : gxGameState, IEventRecv {
    virtual ~GS_Loading(); // slot +0x00 0x25838
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x25f70
    virtual int Create(); // slot +0x0C 0x23db8
    virtual void Release(); // slot +0x10 0x23b5c
    virtual void Update(); // slot +0x14 0x24900
    virtual void Render(); // slot +0x18 0x23aba
    virtual void Resume(); // slot +0x20 0x23ab4
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x28 0x23bc0

    GS_Loading(); // 0x25ace
    void HandleDisconnect(); // 0x23c94
    void Disconnect(int); // 0x248b0

    CLevel *m_level; // +0x14
    std::string m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    std::string m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    LoadingFX *m_loadingFX; // +0x30
    std::string m_unk_34; // +0x34
    std::string m_unk_38; // +0x38
    std::string m_unk_3C; // +0x3C
    std::string m_unk_40; // +0x40
    GS_Test *m_gs_Test; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    bool m_unk_58; // +0x58
    bool m_unk_59; // +0x59
};
SIZE_IS(GS_Loading, 0x5C);
AT(GS_Loading, m_level, 0x14);
AT(GS_Loading, m_unk_38, 0x38);
AT(GS_Loading, m_unk_59, 0x59);
