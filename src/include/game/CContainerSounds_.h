#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct CContainerSounds_ {
    CContainerSounds_(); // 0x65450
    CContainerSounds_(const CContainerSounds_ &); // 0x65c7a
    ~CContainerSounds_() throw(); // 0x65cd2
    void Load(CMemoryStream *); // 0x6574e
    CContainerSounds_ &operator=(const CContainerSounds_ &); // 0x65a54

    glitch::core::stringc m_unk_0; // +0x0
    glitch::core::stringc m_unk_4; // +0x4
};
SIZE_IS(CContainerSounds_, 0x8);
AT(CContainerSounds_, m_unk_0, 0x0);
AT(CContainerSounds_, m_unk_4, 0x4);
