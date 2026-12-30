#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada { namespace animation_track {
// size not seen, from glitch::collada::animation_track::CBlender<glitch::core::quaternion, 1, glitch::core::quaternion>
template<typename T0, int T1, typename T2> struct CBlender {
    HEADER_INLINE static void getAddedValueEx(void *, float *, int, void *); // 0x2bbd3f
    HEADER_INLINE static void getBlendedValueEx(void *, float *, int, void *); // 0x2bc379
};
}}}
