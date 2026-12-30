#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada { namespace animation_track {
// size not seen, from glitch::collada::animation_track::CInterpreter<glitch::collada::animation_track::CSceneNodeScaleZEx<short>, float, 3, glitch::collada::animation_track
template<typename T0, typename T1, int T2, typename T3> struct CInterpreter {
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, void *); // 0x2be83a
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *); // 0x2be8bd
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, void *); // 0x2c10dc
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, float, void *); // 0x2c11f7
};
}}}
