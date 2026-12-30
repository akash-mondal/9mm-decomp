#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CContainerDestroySound {
    FORCE_INLINE ~CContainerDestroySound() throw() {}

    glitch::core::stringc m_unk_0; // +0x0
};
SIZE_IS(CContainerDestroySound, 0x4);
AT(CContainerDestroySound, m_unk_0, 0x0);
