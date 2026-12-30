#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size not seen
struct c8stringcomp {
    bool operator()(const char *a, const char *b) const { if (strcasecmp(a, b) < 0) return true; return false; }
};
}
