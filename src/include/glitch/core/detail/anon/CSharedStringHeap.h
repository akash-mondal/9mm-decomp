#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core { namespace detail { namespace {
// size not seen
struct CSharedStringHeap {
    struct SEqual;
    struct SHash;

    static unsigned char EmptyString[8]; // 0x55c180
};
}}}}
