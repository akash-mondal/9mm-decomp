#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "glitch/core/vector2d.h"
#include "glitch/video/SColor.h"

// size 0x14
struct CComponentBuiltinPlane : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinPlane() HEADER_EMPTY_BODY // slot +0x00 0x96d64

    HEADER_INLINE void Load(CMemoryStream *); // 0x96ce8

    glitch::core::vector2df m_unk_4; // +0x4
    int m_unk_C; // +0xC
    glitch::video::SColor m_color; // +0x10
};
SIZE_IS(CComponentBuiltinPlane, 0x14);
AT(CComponentBuiltinPlane, m_unk_4, 0x4);
AT(CComponentBuiltinPlane, m_color, 0x10);
