#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CMemoryStream.h"
#include "game/IComponentBase.h"

// size 0x8
struct CComponentAffectable : IComponentBase {
    HEADER_INLINE virtual ~CComponentAffectable() HEADER_EMPTY_BODY // slot +0x00 0x82b58

    void Load(CMemoryStream *stream) { m_unk_4 = stream->ReadFloat(); } // inlined everywhere

    float m_unk_4; // +0x4
};
SIZE_IS(CComponentAffectable, 0x8);
AT(CComponentAffectable, m_unk_4, 0x4);
