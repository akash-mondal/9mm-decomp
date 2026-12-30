#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CAnimationTrackEx.h"

namespace glitch { namespace collada { namespace animation_track {
// size about 0x4 (never allocated alone)
struct CWeightEx : glitch::collada::CAnimationTrackEx {
    HEADER_INLINE virtual ~CWeightEx(); // slot +0x00 0x2b51a6
    HEADER_INLINE virtual int getValueSize() const; // slot +0x08 0x2b4f3c
    HEADER_INLINE virtual void getIdentityValue(void *) const; // slot +0x0C 0x2b4f46
    HEADER_INLINE virtual void getBlendedValue(void *, float *, int, void *) const; // slot +0x10 0x2b4f54
    HEADER_INLINE virtual void getAddedValue(void *, float *, int, void *) const; // slot +0x14 0x2b51c8
    HEADER_INLINE virtual void applyBlendedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x18 0x2b51fe
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *) const; // slot +0x20 0x2b513c
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *) const; // slot +0x24 0x2b5112
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *) const; // slot +0x28 0x2b507c
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *) const; // slot +0x2C 0x2b5060
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x40 0x2b50da
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x48 0x2b5044
    HEADER_INLINE virtual void applyValue(void *, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x70 0x2b5174
    HEADER_INLINE virtual void applyAddedValue(void *, float *, int, void *) const; // slot +0x90 0x2b4f8a
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x94 0x2b4ff6

    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, void *); // 0x2b4fc0
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, void *); // 0x2b5019
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, float, void *); // 0x2b5097

    static CWeightEx s_Instance; // 0x598728
};
}}}
SIZE_IS(glitch::collada::animation_track::CWeightEx, 0x4); // estimated
