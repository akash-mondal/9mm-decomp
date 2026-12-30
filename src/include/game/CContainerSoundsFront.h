#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerSoundsFront {
    HEADER_INLINE CContainerSoundsFront(); // 0xf5dbc
    HEADER_INLINE CContainerSoundsFront(const CContainerSoundsFront &); // 0xf80ec
    HEADER_INLINE ~CContainerSoundsFront() throw() HEADER_EMPTY_BODY // 0xf8144
    HEADER_INLINE void Load(CMemoryStream *); // 0xf61d4
    HEADER_INLINE CContainerSoundsFront &operator=(const CContainerSoundsFront &); // 0xf6920

    glitch::core::stringc m_unk_0; // +0x0
    glitch::core::stringc m_unk_4; // +0x4
};
SIZE_IS(CContainerSoundsFront, 0x8);
AT(CContainerSoundsFront, m_unk_0, 0x0);
AT(CContainerSoundsFront, m_unk_4, 0x4);
