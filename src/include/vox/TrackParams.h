#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x10 (never allocated alone)
struct TrackParams {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
}
SIZE_IS(vox::TrackParams, 0x10); // estimated
AT(vox::TrackParams, m_unk_0, 0x0);
AT(vox::TrackParams, m_unk_C, 0xC);
