#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x4 (never allocated alone)
struct rgba {
    rgba() {} // leaves the colour unset
    FORCE_INLINE rgba(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        pad_0[0] = red;
        pad_0[1] = green;
        pad_0[2] = blue;
        pad_0[3] = alpha;
    }
    FORCE_INLINE void set(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        pad_0[3] = alpha;
        pad_0[2] = blue;
        pad_0[1] = green;
        pad_0[0] = red;
    }
    void read_rgb(gameswf::stream *); // 0x42d95c
    void read_rgba(gameswf::stream *); // 0x42d99a
    void read(gameswf::stream *, int); // 0x42d9cc
    void set_lerp(const gameswf::rgba &, const gameswf::rgba &, float); // 0x42e45c

    unsigned char pad_0[4]; // +0x0
};
}
SIZE_IS(gameswf::rgba, 0x4); // estimated
