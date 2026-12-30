#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CContainerSounds {

    glitch::core::stringc m_unk_0; // +0x0
};
SIZE_IS(CContainerSounds, 0x4);
AT(CContainerSounds, m_unk_0, 0x0);
