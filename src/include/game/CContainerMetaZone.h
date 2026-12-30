#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CContainerMetaZone {

    int m_unk_0; // +0x0
};
SIZE_IS(CContainerMetaZone, 0x4);
AT(CContainerMetaZone, m_unk_0, 0x0);
