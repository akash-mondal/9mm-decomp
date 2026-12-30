#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf { namespace tesselate {
// size about 0x4 (never allocated alone)
struct trapezoid_accepter {
    virtual ~trapezoid_accepter() {} // slot +0x00
    virtual void accept_trapezoid(int, const gameswf::tesselate::trapezoid &) = 0; // slot +0x08
    virtual void accept_line_strip(int, const gameswf::point *, int) = 0; // slot +0x0C
};
}}
SIZE_IS(gameswf::tesselate::trapezoid_accepter, 0x4); // estimated
