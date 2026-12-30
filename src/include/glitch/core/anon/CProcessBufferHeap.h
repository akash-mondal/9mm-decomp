#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core { namespace {
// size not seen
struct CProcessBufferHeap {
    static int setSize(int, bool); // 0x2f3146
    int dump(glitch::ILogger *, glitch::ELOG_LEVEL) const; // 0x2f3274
};
}}}
