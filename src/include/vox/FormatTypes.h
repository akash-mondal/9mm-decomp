#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x4 (never allocated alone)
struct FormatTypes {

    int m_unk_0; // +0x0
};
}
SIZE_IS(vox::FormatTypes, 0x4); // estimated
AT(vox::FormatTypes, m_unk_0, 0x0);
