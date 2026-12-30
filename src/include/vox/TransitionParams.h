#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
struct TransitionParams {
    int m_ruleIndex; // +0x0
    int m_resetPlaylist; // +0x4
};
}
SIZE_IS(vox::TransitionParams, 0x8);
