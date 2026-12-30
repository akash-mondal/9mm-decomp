#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size not seen
struct SStringLess {
    bool operator()(const char *a, const char *b) const { return strcmp(a, b) < 0; }
};
}}
