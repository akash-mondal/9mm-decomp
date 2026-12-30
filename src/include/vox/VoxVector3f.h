#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0xC (never allocated alone)
struct VoxVector3f {

    int m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
};
}
SIZE_IS(vox::VoxVector3f, 0xC); // estimated
AT(vox::VoxVector3f, m_unk_0, 0x0);
AT(vox::VoxVector3f, m_unk_8, 0x8);
