#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core { namespace detail { namespace sidedcollection {
// size not seen
struct SEmptyProperties {
    template<typename T> void onRemove(T &) {}
};
}}}}
