#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada { namespace animation_track {
// size not seen, from glitch::collada::animation_track::CApplyValueEx<unsigned char[4], glitch::collada::animation_track::CMixin<unsigned char, 4, glitch::collada::animatio
template<typename T0, typename T1> struct CApplyValueEx {
    HEADER_INLINE static void applyBlendedValueEx(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *); // 0x2c2ab2
    HEADER_INLINE static void applyKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *); // 0x2cb1e2
    HEADER_INLINE static void applyKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *); // 0x2cb267
    HEADER_INLINE static void applyAddedValueEx(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *); // 0x2cb31e
};
}}}
