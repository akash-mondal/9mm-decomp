#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf { namespace tesselate_new {
// size about 0x4 (never allocated alone)
struct mesh_accepter {
    virtual ~mesh_accepter() {} // slot +0x00
    virtual void begin_trilist(int style, int expected_triangle_count) = 0; // slot +0x08
    virtual void accept_trilist_batch(gameswf::point *tri_list, int point_count) = 0; // slot +0x0C
    virtual void end_trilist() = 0; // slot +0x10
    virtual void accept_line_strip(int style, const gameswf::point *coords, int coord_count) = 0; // slot +0x14
    virtual void end_shape() = 0; // slot +0x18
};
}}
SIZE_IS(gameswf::tesselate_new::mesh_accepter, 0x4); // estimated
