#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CContainerAnimFile_ {

    glitch::core::stringc m_unk_0; // +0x0
};
SIZE_IS(CContainerAnimFile_, 0x4);
AT(CContainerAnimFile_, m_unk_0, 0x0);
