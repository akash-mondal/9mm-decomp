#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CMemoryStream.h"
#include "game/IComponentBase.h"

// size 0x8
struct CComponentCivilianAI : IComponentBase {
    HEADER_INLINE virtual ~CComponentCivilianAI() HEADER_EMPTY_BODY // slot +0x00 0xf7cda

    void Load(CMemoryStream *stream) { stream->ReadString(m_unk_4); } // inlined everywhere

    glitch::core::stringc m_unk_4; // +0x4
};
SIZE_IS(CComponentCivilianAI, 0x8);
AT(CComponentCivilianAI, m_unk_4, 0x4);
