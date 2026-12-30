#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x4 (never allocated alone)
struct ISplitSegmentChoiceCallback {

    int m_unk_0; // +0x0
};
}}
SIZE_IS(glitch::scene::ISplitSegmentChoiceCallback, 0x4); // estimated
AT(glitch::scene::ISplitSegmentChoiceCallback, m_unk_0, 0x0);
