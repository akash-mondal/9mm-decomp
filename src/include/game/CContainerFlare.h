#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CMemoryStream.h"

// size 0x10
struct CContainerFlare {
    HEADER_INLINE void Load(CMemoryStream *stream) // 0x1e4c4
        HEADER_BODY({
            stream->ReadString(m_unk_0);
            m_unk_4 = stream->ReadChar() != 0;
            m_unk_8 = stream->ReadFloat();
            m_unk_C = stream->ReadFloat();
        })

    glitch::core::stringc m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
};
SIZE_IS(CContainerFlare, 0x10);
AT(CContainerFlare, m_unk_0, 0x0);
AT(CContainerFlare, m_unk_C, 0xC);
