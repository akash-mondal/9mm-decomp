#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CContainerAnimFile {

    glitch::core::stringc m_unk_0; // +0x0
};
SIZE_IS(CContainerAnimFile, 0x4);
AT(CContainerAnimFile, m_unk_0, 0x0);
