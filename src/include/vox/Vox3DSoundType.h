#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x4 (never allocated alone)
struct Vox3DSoundType {

    int m_unk_0; // +0x0
};
}
SIZE_IS(vox::Vox3DSoundType, 0x4); // estimated
AT(vox::Vox3DSoundType, m_unk_0, 0x0);
