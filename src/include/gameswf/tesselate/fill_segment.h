#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf { namespace tesselate {
// size about 0x1C (never allocated alone)
struct fill_segment {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
};
}}
SIZE_IS(gameswf::tesselate::fill_segment, 0x1C); // estimated
AT(gameswf::tesselate::fill_segment, m_unk_0, 0x0);
AT(gameswf::tesselate::fill_segment, m_unk_C, 0xC);
AT(gameswf::tesselate::fill_segment, m_unk_18, 0x18);
