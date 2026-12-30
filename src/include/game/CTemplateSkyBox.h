#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBuiltinSkyBox.h"

// size about 0x10 (never allocated alone)
struct CTemplateSkyBox : CComponentBuiltinSkyBox {
    HEADER_INLINE virtual ~CTemplateSkyBox() HEADER_EMPTY_BODY // slot +0x00 0x206b6

    HEADER_INLINE void Load(CMemoryStream *); // 0x1e6ca

    int m_unk_C; // +0xC
};
SIZE_IS(CTemplateSkyBox, 0x10); // estimated
AT(CTemplateSkyBox, m_unk_C, 0xC);
