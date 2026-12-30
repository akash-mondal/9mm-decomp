#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0xBC
struct CComponentPlayerControl : IComponentBase {
    HEADER_INLINE virtual ~CComponentPlayerControl() HEADER_EMPTY_BODY // slot +0x00 0xf6e26

    HEADER_INLINE void Load(CMemoryStream *); // 0xf6486

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    bool m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    bool m_unk_5C; // +0x5C
    bool m_unk_5D; // +0x5D
    float m_unk_60; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    bool m_unk_74; // +0x74
    float m_unk_78; // +0x78
    float m_unk_7C; // +0x7C
    float m_unk_80; // +0x80
    float m_unk_84; // +0x84
    float m_unk_88; // +0x88
    float m_unk_8C; // +0x8C
    float m_unk_90; // +0x90
    float m_unk_94; // +0x94
    bool m_unk_98; // +0x98
    float m_unk_9C; // +0x9C
    float m_unk_A0; // +0xA0
    float m_unk_A4; // +0xA4
    float m_unk_A8; // +0xA8
    float m_unk_AC; // +0xAC
    float m_unk_B0; // +0xB0
    float m_unk_B4; // +0xB4
    float m_unk_B8; // +0xB8
};
SIZE_IS(CComponentPlayerControl, 0xBC);
AT(CComponentPlayerControl, m_unk_4, 0x4);
AT(CComponentPlayerControl, m_unk_5D, 0x5D);
AT(CComponentPlayerControl, m_unk_B8, 0xB8);
