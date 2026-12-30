#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CAnimationTrackEx.h"

namespace glitch { namespace collada { namespace animation_track {
// size about 0x4 (never allocated alone)
struct CVisibilityEx : glitch::collada::CAnimationTrackEx {
    HEADER_INLINE virtual ~CVisibilityEx(); // slot +0x00 0x2b4bee
    HEADER_INLINE virtual int getValueSize() const; // slot +0x08 0x2b4a50
    HEADER_INLINE virtual void getIdentityValue(void *) const; // slot +0x0C 0x2b4a5a
    HEADER_INLINE virtual void getBlendedValue(void *, float *, int, void *) const; // slot +0x10 0x2b4a68
    HEADER_INLINE virtual void getAddedValue(void *, float *, int, void *) const; // slot +0x14 0x2b4aa6
    HEADER_INLINE virtual void applyBlendedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x18 0x2b4d24
    HEADER_INLINE virtual void applyAddedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x1C 0x2b4c98
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *) const; // slot +0x20 0x2b4bb6
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *) const; // slot +0x24 0x2b4b8c
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *) const; // slot +0x28 0x2b4b38
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *) const; // slot +0x2C 0x2b4b1c
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x40 0x2b4e84
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x48 0x2b4dd4
    HEADER_INLINE virtual void applyValue(void *, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x70 0x2b4d48
    HEADER_INLINE virtual void retrieveValue(void *, void *) const; // slot +0x8C 0x2b4a38
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x90 0x2b4e46
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x94 0x2b4db2

    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, void *); // 0x2b4ae3
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, float, void *); // 0x2b4b53
    HEADER_INLINE static void applyAddedValueEx(void *, float *, int, void *); // 0x2b4c30
    HEADER_INLINE static void applyBlendedValueEx(void *, float *, int, void *); // 0x2b4cbb
    HEADER_INLINE static void applyKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *); // 0x2b4d62
    HEADER_INLINE static void applyKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *); // 0x2b4df7

    static CVisibilityEx s_Instance; // 0x598724
};
}}}
SIZE_IS(glitch::collada::animation_track::CVisibilityEx, 0x4); // estimated
