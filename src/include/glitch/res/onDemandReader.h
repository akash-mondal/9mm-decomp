#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace res {
// size about 0x4 (never allocated alone)
struct onDemandReader {
    virtual ~onDemandReader() {} // slot +0x00
    virtual int read(int, int, void *) = 0; // size, offset, target // slot +0x08
    virtual int read(int, int, void *, void (*)(int, int, void *, void *), void *) = 0; // slot +0x0C
};
}}
SIZE_IS(glitch::res::onDemandReader, 0x4); // estimated
