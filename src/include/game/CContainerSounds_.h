#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerSounds_ {
    HEADER_INLINE CContainerSounds_(); // 0x65450
    HEADER_INLINE CContainerSounds_(const CContainerSounds_ &); // 0x65c7a
    HEADER_INLINE ~CContainerSounds_() throw() HEADER_EMPTY_BODY // 0x65cd2
    HEADER_INLINE void Load(CMemoryStream *); // 0x6574e
    HEADER_INLINE CContainerSounds_ &operator=(const CContainerSounds_ &); // 0x65a54

    glitch::core::stringc m_unk_0; // +0x0
    glitch::core::stringc m_unk_4; // +0x4
};
SIZE_IS(CContainerSounds_, 0x8);
AT(CContainerSounds_, m_unk_0, 0x0);
AT(CContainerSounds_, m_unk_4, 0x4);
