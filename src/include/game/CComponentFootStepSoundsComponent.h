#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerSoundsForSurfaces.h"

// size 0x14
struct CComponentFootStepSoundsComponent : IComponentBase {
    HEADER_INLINE virtual ~CComponentFootStepSoundsComponent() HEADER_EMPTY_BODY // slot +0x00 0x9cbfa

    HEADER_INLINE void Load(CMemoryStream *); // 0x9d538

    int m_unk_4; // +0x4
    std::vector<CContainerSoundsForSurfaces> m_unk_8; // +0x8
};
SIZE_IS(CComponentFootStepSoundsComponent, 0x14);
AT(CComponentFootStepSoundsComponent, m_unk_4, 0x4);
AT(CComponentFootStepSoundsComponent, m_unk_8, 0x8);
