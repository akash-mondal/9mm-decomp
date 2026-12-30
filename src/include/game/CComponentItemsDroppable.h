#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerItemsToDrop.h"

// size 0x14
struct CComponentItemsDroppable : IComponentBase {
    HEADER_INLINE virtual ~CComponentItemsDroppable() HEADER_EMPTY_BODY // slot +0x00 0xa7e3e

    HEADER_INLINE void Load(CMemoryStream *); // 0xa802a

    bool m_unk_4; // +0x4
    std::vector<CContainerItemsToDrop> m_unk_8; // +0x8
};
SIZE_IS(CComponentItemsDroppable, 0x14);
AT(CComponentItemsDroppable, m_unk_4, 0x4);
AT(CComponentItemsDroppable, m_unk_8, 0x8);
