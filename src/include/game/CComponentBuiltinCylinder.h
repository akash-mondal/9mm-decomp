#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "glitch/video/SColor.h"

// size 0x34
struct CComponentBuiltinCylinder : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinCylinder() HEADER_EMPTY_BODY // slot +0x00 0x95914

    HEADER_INLINE void Load(CMemoryStream *); // 0x957da

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    int m_unk_10; // +0x10
    glitch::video::SColor m_unk_14; // +0x14
    int m_unk_18; // +0x18
    glitch::video::SColor m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    glitch::video::SColor m_unk_2C; // +0x2C
    glitch::video::SColor m_unk_30; // +0x30
};
SIZE_IS(CComponentBuiltinCylinder, 0x34);
AT(CComponentBuiltinCylinder, m_unk_4, 0x4);
AT(CComponentBuiltinCylinder, m_unk_1C, 0x1C);
AT(CComponentBuiltinCylinder, m_unk_30, 0x30);
