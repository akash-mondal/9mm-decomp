#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CMemoryStream.h"
#include "game/IComponentBase.h"

// size 0x8
struct CComponentThrowable : IComponentBase {
    HEADER_INLINE virtual ~CComponentThrowable() HEADER_EMPTY_BODY // slot +0x00 0xf6d06

    void Load(CMemoryStream *stream) { m_unk_4 = stream->ReadChar() != 0; } // inlined everywhere

    bool m_unk_4; // +0x4
};
SIZE_IS(CComponentThrowable, 0x8);
