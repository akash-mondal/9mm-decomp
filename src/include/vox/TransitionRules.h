#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/TransitionRule.h"

namespace vox {
struct TransitionRules {
    TransitionRules() : m_count(0), m_rules(0) {}

    int m_count; // +0x0
    vox::TransitionRule *m_rules; // +0x4
};
}
SIZE_IS(vox::TransitionRules, 0x8);
