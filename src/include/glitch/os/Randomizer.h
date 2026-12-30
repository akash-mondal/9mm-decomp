#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace os {
// size not seen
struct Randomizer {
    static int rand(); // 0x33320c

    static int Seed; // 0x51cc1c
};
}}
