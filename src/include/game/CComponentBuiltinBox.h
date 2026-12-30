#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"

// size 0x40
struct CComponentBuiltinBox : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinBox() HEADER_EMPTY_BODY // slot +0x00 0x94fac

    HEADER_INLINE void Load(CMemoryStream *); // 0x94e12

    glitch::core::vector3df m_unk_4; // +0x4
    int m_unk_10; // +0x10
    glitch::video::SColor m_unk_14; // +0x14
    int m_unk_18; // +0x18
    glitch::video::SColor m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    glitch::video::SColor m_unk_24; // +0x24
    int m_unk_28; // +0x28
    glitch::video::SColor m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    glitch::video::SColor m_unk_34; // +0x34
    int m_unk_38; // +0x38
    glitch::video::SColor m_unk_3C; // +0x3C
};
SIZE_IS(CComponentBuiltinBox, 0x40);
AT(CComponentBuiltinBox, m_unk_4, 0x4);
AT(CComponentBuiltinBox, m_unk_24, 0x24);
AT(CComponentBuiltinBox, m_unk_3C, 0x3C);
