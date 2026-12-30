#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x5C
struct CComponentRemotePlayerComponent : IComponentBase {
    HEADER_INLINE virtual ~CComponentRemotePlayerComponent() HEADER_EMPTY_BODY // slot +0x00 0xd8b36

    HEADER_INLINE void Load(CMemoryStream *); // 0xd8b7a

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_unk_58; // +0x58
};
SIZE_IS(CComponentRemotePlayerComponent, 0x5C);
AT(CComponentRemotePlayerComponent, m_unk_4, 0x4);
AT(CComponentRemotePlayerComponent, m_unk_30, 0x30);
AT(CComponentRemotePlayerComponent, m_unk_58, 0x58);
