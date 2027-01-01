#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerSoundsBack.h"
#include "game/CContainerSoundsFront.h"

// size 0x1C
struct CComponentSoundPortal : IComponentBase {
    HEADER_INLINE virtual ~CComponentSoundPortal() HEADER_EMPTY_BODY // slot +0x00 0xf81b0

    HEADER_INLINE CComponentSoundPortal(); // 0xf5ee0
    HEADER_INLINE void Load(CMemoryStream *); // 0xf8490

    std::vector<CContainerSoundsFront> m_unk_4; // +0x4
    std::vector<CContainerSoundsBack> m_unk_10; // +0x10
};
SIZE_IS(CComponentSoundPortal, 0x1C);
AT(CComponentSoundPortal, m_unk_4, 0x4);
AT(CComponentSoundPortal, m_unk_10, 0x10);

inline CComponentSoundPortal::CComponentSoundPortal()
{
}
