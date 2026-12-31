#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CMemoryStream.h"
#include "game/IComponentBase.h"

// size 0x8
struct CComponentDebugDraw : IComponentBase {
    HEADER_INLINE virtual ~CComponentDebugDraw() HEADER_EMPTY_BODY // slot +0x00 0x964f6

    void Load(CMemoryStream *stream) { m_unk_4 = stream->ReadInt(); } // inlined everywhere

    int m_unk_4; // +0x4
};
SIZE_IS(CComponentDebugDraw, 0x8);
AT(CComponentDebugDraw, m_unk_4, 0x4);
