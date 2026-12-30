#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf { namespace tesselate {
// size about 0x18 (never allocated alone)
struct trapezoid {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
}}
SIZE_IS(gameswf::tesselate::trapezoid, 0x18); // estimated
AT(gameswf::tesselate::trapezoid, m_unk_0, 0x0);
AT(gameswf::tesselate::trapezoid, m_unk_C, 0xC);
AT(gameswf::tesselate::trapezoid, m_unk_14, 0x14);
