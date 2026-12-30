#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct CContainerGrenadeSound {

    glitch::core::stringc m_unk_0; // +0x0
};
SIZE_IS(CContainerGrenadeSound, 0x4);
AT(CContainerGrenadeSound, m_unk_0, 0x0);
