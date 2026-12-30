#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x4 (never allocated alone)
struct IAnimationTrackEx {
    virtual ~IAnimationTrackEx() {} // slot +0x00
    virtual int getValueSize() const = 0; // slot +0x08
    virtual void getIdentityValue(void *) const = 0; // slot +0x0C
    virtual void getBlendedValue(void *, float *, int, void *) const = 0; // slot +0x10
    virtual void getAddedValue(void *, float *, int, void *) const = 0; // slot +0x14
    HEADER_INLINE virtual void applyBlendedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x18 0x2b9aca
    HEADER_INLINE virtual void applyAddedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x1C 0x2b9ad0
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *) const = 0; // slot +0x20
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *) const = 0; // slot +0x24
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *) const = 0; // slot +0x28
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *) const = 0; // slot +0x2C
    HEADER_INLINE virtual void getBlendedValue(void *, float *, int, void *, float) const; // slot +0x30 0x2b9ad6
    HEADER_INLINE virtual void getAddedValue(void *, float *, int, void *, float) const; // slot +0x34 0x2b9adc
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *, float) const; // slot +0x38 0x2b9ae2
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *, float) const; // slot +0x3C 0x2b9ae8
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x40 0x2b9aee
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *) const; // slot +0x44 0x2b9afc
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x48 0x2b9b0a
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *) const; // slot +0x4C 0x2b9b18
    HEADER_INLINE virtual void applyBlendedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *, float) const; // slot +0x50 0x2b9b26
    HEADER_INLINE virtual void applyAddedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *, float) const; // slot +0x54 0x2b9b2c
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *, float) const; // slot +0x58 0x2b9b32
    HEADER_INLINE virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *, float) const; // slot +0x5C 0x2b9b38
};
}}
SIZE_IS(glitch::collada::IAnimationTrackEx, 0x4); // estimated
