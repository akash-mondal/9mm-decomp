#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CContainerSurfaceSoundList {

    glitch::core::stringc m_unk_0; // +0x0
};
SIZE_IS(CContainerSurfaceSoundList, 0x4);
AT(CContainerSurfaceSoundList, m_unk_0, 0x0);
