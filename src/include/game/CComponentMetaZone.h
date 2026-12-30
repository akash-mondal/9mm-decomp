#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerZone.h"

// size 0x10
struct CComponentMetaZone : IComponentBase {
    HEADER_INLINE virtual ~CComponentMetaZone() HEADER_EMPTY_BODY // slot +0x00 0x1cca6

    HEADER_INLINE void Load(CMemoryStream *); // 0x1e2d8

    std::vector<CContainerZone> m_unk_4; // +0x4
};
SIZE_IS(CComponentMetaZone, 0x10);
AT(CComponentMetaZone, m_unk_4, 0x4);
