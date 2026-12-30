#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CAnimationTrackEx.h"

namespace glitch { namespace collada { namespace animation_track {
// size about 0x4 (never allocated alone)
struct CVisibilityEx : glitch::collada::CAnimationTrackEx {
    virtual ~CVisibilityEx(); // slot +0x00 0x2b4bee
    virtual int getValueSize() const; // slot +0x08 0x2b4a50
    virtual void getIdentityValue(void *) const; // slot +0x0C 0x2b4a5a
    virtual void getBlendedValue(void *, float *, int, void *) const; // slot +0x10 0x2b4a68
    virtual void getAddedValue(void *, float *, int, void *) const; // slot +0x14 0x2b4aa6
    virtual void applyBlendedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x18 0x2b4d24
    virtual void applyAddedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x1C 0x2b4c98
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *) const; // slot +0x20 0x2b4bb6
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *) const; // slot +0x24 0x2b4b8c
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *) const; // slot +0x28 0x2b4b38
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *) const; // slot +0x2C 0x2b4b1c
    virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x40 0x2b4e84
    virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x48 0x2b4dd4
    virtual void applyValue(void *, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x70 0x2b4d48
    virtual void retrieveValue(void *, void *) const; // slot +0x8C 0x2b4a38
    virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x90 0x2b4e46
    virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x94 0x2b4db2

    static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, void *); // 0x2b4ae3
    static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, float, void *); // 0x2b4b53
    static void applyAddedValueEx(void *, float *, int, void *); // 0x2b4c30
    static void applyBlendedValueEx(void *, float *, int, void *); // 0x2b4cbb
    static void applyKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *); // 0x2b4d62
    static void applyKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *); // 0x2b4df7

    static int s_Instance; // 0x598724
};
}}}
SIZE_IS(glitch::collada::animation_track::CVisibilityEx, 0x4); // estimated
