#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CContainerZone_ {

    int m_unk_0; // +0x0
};
SIZE_IS(CContainerZone_, 0x4);
AT(CContainerZone_, m_unk_0, 0x0);
