#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x8 (never allocated alone)
struct TransitionParams {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
}
SIZE_IS(vox::TransitionParams, 0x8); // estimated
AT(vox::TransitionParams, m_unk_0, 0x0);
AT(vox::TransitionParams, m_unk_4, 0x4);
