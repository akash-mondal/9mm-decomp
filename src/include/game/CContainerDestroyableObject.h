#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CContainerDestroyableObject {

    int m_unk_0; // +0x0
};
SIZE_IS(CContainerDestroyableObject, 0x4);
AT(CContainerDestroyableObject, m_unk_0, 0x0);
