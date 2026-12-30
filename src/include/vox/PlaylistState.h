#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x1C (never allocated alone)
struct PlaylistState {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    std::vector<vox::SegmentGroup *, vox::SAllocator<vox::SegmentGroup *> > *m_unk_18; // +0x18
};
}
SIZE_IS(vox::PlaylistState, 0x1C); // estimated
AT(vox::PlaylistState, m_unk_0, 0x0);
AT(vox::PlaylistState, m_unk_C, 0xC);
AT(vox::PlaylistState, m_unk_18, 0x18);
