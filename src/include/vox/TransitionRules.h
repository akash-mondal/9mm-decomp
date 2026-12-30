#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x8 (never allocated alone)
struct TransitionRules {

    char pad_0[4]; // +0x0
    int m_unk_4; // +0x4
};
}
SIZE_IS(vox::TransitionRules, 0x8); // estimated
AT(vox::TransitionRules, m_unk_4, 0x4);
