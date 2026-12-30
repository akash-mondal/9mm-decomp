#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerCoverPoint.h"

// size 0x10
struct CComponentBuiltinCover : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinCover() HEADER_EMPTY_BODY // slot +0x00 0xf0ac4

    HEADER_INLINE void Load(CMemoryStream *); // 0xf0e7e

    std::vector<CContainerCoverPoint> m_unk_4; // +0x4
};
SIZE_IS(CComponentBuiltinCover, 0x10);
AT(CComponentBuiltinCover, m_unk_4, 0x4);
