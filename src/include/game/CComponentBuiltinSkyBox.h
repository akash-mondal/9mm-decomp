#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0xC
struct CComponentBuiltinSkyBox : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinSkyBox() HEADER_EMPTY_BODY // slot +0x00 0x20662

    HEADER_INLINE void Load(CMemoryStream *); // 0x1e692

    glitch::core::stringc m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    char pad_9[3]; // +0x9
};
SIZE_IS(CComponentBuiltinSkyBox, 0xC);
AT(CComponentBuiltinSkyBox, m_unk_4, 0x4);
AT(CComponentBuiltinSkyBox, m_unk_8, 0x8);
