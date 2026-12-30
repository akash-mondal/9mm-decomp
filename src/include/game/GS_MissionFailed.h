#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEventRecv.h"
#include "glitch/video/SColor.h"
#include "game/gxGameState.h"

// size 0x3C
struct GS_MissionFailed : gxGameState, IEventRecv {
    virtual ~GS_MissionFailed(); // slot +0x00 0x144eb8
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x146796
    virtual int Create(); // slot +0x0C 0x146258
    virtual void Release(); // slot +0x10 0x1460b6
    virtual void Update(); // slot +0x14 0x145004
    virtual void Render(); // slot +0x18 0x144d82
    virtual void Resume(); // slot +0x20 0x144d7c
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x28 0x1458b0

    GS_MissionFailed(); // 0x144f36

    FlashButton *m_unk_14; // +0x14
    FlashButton *m_unk_18; // +0x18
    glitch::video::SColor m_unk_1C; // +0x1C
    glitch::video::SColor m_unk_20; // +0x20
    FlashCharacter *m_flashCharacter; // +0x24
    float m_unk_28; // +0x28
    bool m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    bool m_unk_34; // +0x34
    bool m_unk_35; // +0x35
    int m_unk_38; // +0x38
};
SIZE_IS(GS_MissionFailed, 0x3C);
AT(GS_MissionFailed, m_unk_14, 0x14);
AT(GS_MissionFailed, m_unk_28, 0x28);
AT(GS_MissionFailed, m_unk_38, 0x38);
