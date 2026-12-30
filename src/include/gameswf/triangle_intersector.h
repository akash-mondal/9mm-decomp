#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct triangle_intersector {
    triangle_intersector(); // 0x42251a
    ~triangle_intersector(); // 0x422f44
    void process(gameswf::point *, gameswf::point *, gameswf::array<gameswf::point> &); // 0x422f8e

    gameswf::tesselator_accepter *m_tesselator_accepter; // +0x0
};
}
SIZE_IS(gameswf::triangle_intersector, 0x4); // estimated
AT(gameswf::triangle_intersector, m_tesselator_accepter, 0x0);
