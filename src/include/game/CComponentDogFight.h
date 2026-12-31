#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CMemoryStream.h"
#include "game/IComponentBase.h"

// size 0x8
struct CComponentDogFight : IComponentBase {
    HEADER_INLINE virtual ~CComponentDogFight() HEADER_EMPTY_BODY // slot +0x00 0xf6f0c

    void Load(CMemoryStream *stream) { m_unk_4 = stream->ReadChar() != 0; } // inlined everywhere

    bool m_unk_4; // +0x4
};
SIZE_IS(CComponentDogFight, 0x8);
AT(CComponentDogFight, m_unk_4, 0x4);
