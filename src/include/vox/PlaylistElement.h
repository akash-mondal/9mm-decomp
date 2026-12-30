#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x14 (never allocated alone)
struct PlaylistElement {
    PlaylistElement(); // 0x1e447e
    void Reset(); // 0x1e44a8

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
}
SIZE_IS(vox::PlaylistElement, 0x14); // estimated
AT(vox::PlaylistElement, m_unk_0, 0x0);
AT(vox::PlaylistElement, m_unk_8, 0x8);
AT(vox::PlaylistElement, m_unk_10, 0x10);
