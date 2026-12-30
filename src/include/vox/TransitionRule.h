#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// How the music goes from one state to another.
struct TransitionRule {
    int m_playlistMode; // +0x0
    int m_type; // +0x4
    int m_entryPoint; // +0x8
    int m_exitPoint; // +0xC
    float m_fadeInStart; // +0x10
    float m_fadeInEnd; // +0x14
    float m_fadeOutLength; // +0x18
    float m_fadeOutDelay; // +0x1C
    int m_unk_20; // +0x20
};
}
SIZE_IS(vox::TransitionRule, 0x24);
AT(vox::TransitionRule, m_fadeInStart, 0x10);
