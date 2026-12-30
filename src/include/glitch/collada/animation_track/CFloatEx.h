#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CAnimationTrackEx.h"

namespace glitch { namespace collada { namespace animation_track {
// size about 0x4 (never allocated alone)
struct CFloatEx : glitch::collada::CAnimationTrackEx {
    HEADER_INLINE virtual ~CFloatEx(); // slot +0x00 0x2b3808
    HEADER_INLINE virtual int getValueSize() const; // slot +0x08 0x2b35a8
    HEADER_INLINE virtual void getIdentityValue(void *) const; // slot +0x0C 0x2b35b2
    HEADER_INLINE virtual void getBlendedValue(void *, float *, int, void *) const; // slot +0x10 0x2b35c0
    HEADER_INLINE virtual void getAddedValue(void *, float *, int, void *) const; // slot +0x14 0x2b35f6
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *) const; // slot +0x20 0x2b37d0
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *) const; // slot +0x24 0x2b3748
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *) const; // slot +0x28 0x2b36e2
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *) const; // slot +0x2C 0x2b3694
    HEADER_INLINE virtual void applyValue(void *, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x70 0x2b362c

    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, void *); // 0x2b365e
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, void *); // 0x2b36b7
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *); // 0x2b36fd
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, float, void *); // 0x2b378e

    static CFloatEx s_Instance; // 0x598718
};
}}}
SIZE_IS(glitch::collada::animation_track::CFloatEx, 0x4); // estimated
