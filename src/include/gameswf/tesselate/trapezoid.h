#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf { namespace tesselate {
// size about 0x18 (never allocated alone)
struct trapezoid {

    float m_y0; // +0x0
    float m_y1; // +0x4
    float m_lx0; // +0x8
    float m_lx1; // +0xC
    float m_rx0; // +0x10
    float m_rx1; // +0x14
};
}}
SIZE_IS(gameswf::tesselate::trapezoid, 0x18); // estimated
AT(gameswf::tesselate::trapezoid, m_y0, 0x0);
AT(gameswf::tesselate::trapezoid, m_lx1, 0xC);
AT(gameswf::tesselate::trapezoid, m_rx1, 0x14);
