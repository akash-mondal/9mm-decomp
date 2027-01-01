#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBase.h"

// size 0x34
struct CTemplateSpawnpoint : CComponentBase {
    HEADER_INLINE virtual ~CTemplateSpawnpoint() HEADER_EMPTY_BODY // slot +0x00 0x2058c

    HEADER_INLINE CTemplateSpawnpoint(); // 0x1c5ac
    HEADER_INLINE void Load(CMemoryStream *); // 0x1e5a0

    glitch::core::stringc m_unk_30; // +0x30
};
SIZE_IS(CTemplateSpawnpoint, 0x34);
AT(CTemplateSpawnpoint, m_unk_30, 0x30);

inline CTemplateSpawnpoint::CTemplateSpawnpoint()
{
}
