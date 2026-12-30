#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CContainerSurface {

    int m_unk_0; // +0x0
};
SIZE_IS(CContainerSurface, 0x4);
AT(CContainerSurface, m_unk_0, 0x0);
