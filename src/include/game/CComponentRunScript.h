#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CMemoryStream.h"
#include "game/IComponentBase.h"

// size 0x8
struct CComponentRunScript : IComponentBase {
    HEADER_INLINE virtual ~CComponentRunScript() HEADER_EMPTY_BODY // slot +0x00 0xdb102

    void Load(CMemoryStream *stream) { stream->ReadString(m_unk_4); } // inlined everywhere

    glitch::core::stringc m_unk_4; // +0x4
};
SIZE_IS(CComponentRunScript, 0x8);
AT(CComponentRunScript, m_unk_4, 0x4);
