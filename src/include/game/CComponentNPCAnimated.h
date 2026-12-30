#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerAnimFile.h"

// size 0x10
struct CComponentNPCAnimated : IComponentBase {
    HEADER_INLINE virtual ~CComponentNPCAnimated() HEADER_EMPTY_BODY // slot +0x00 0xb5b7a

    HEADER_INLINE void Load(CMemoryStream *); // 0xb5dd0

    std::vector<CContainerAnimFile> m_unk_4; // +0x4
};
SIZE_IS(CComponentNPCAnimated, 0x10);
AT(CComponentNPCAnimated, m_unk_4, 0x4);
