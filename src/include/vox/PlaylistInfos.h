#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x8 (never allocated alone)
struct PlaylistInfos {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
}
SIZE_IS(vox::PlaylistInfos, 0x8); // estimated
AT(vox::PlaylistInfos, m_unk_0, 0x0);
AT(vox::PlaylistInfos, m_unk_4, 0x4);
