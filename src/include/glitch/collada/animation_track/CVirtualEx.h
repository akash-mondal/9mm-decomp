#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CAnimationTrackEx.h"

namespace glitch { namespace collada { namespace animation_track {
// size about 0x4 (never allocated alone), from glitch::collada::animation_track::CVirtualEx<glitch::collada::animation_track::CApplyValueEx<unsigned char[4], glitch::collada::animation_track::CMixi
template<typename T0> struct CVirtualEx : glitch::collada::CAnimationTrackEx {
    virtual ~CVirtualEx(); // slot +0x00
    virtual int getValueSize() const; // slot +0x08 0x2ba3a4
    virtual void getIdentityValue(void *) const; // slot +0x0C 0x2c2568
    virtual void getBlendedValue(void *, float *, int, void *) const; // slot +0x10 0x2ba332
    virtual void getAddedValue(void *, float *, int, void *) const; // slot +0x14 0x2c26b8
    virtual void applyBlendedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x18 0x2c2b1c
    virtual void applyAddedValue(void *, float *, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x1C 0x2cb388
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *) const; // slot +0x20 0x2c1724
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *) const; // slot +0x24 0x2c4862
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *) const; // slot +0x28 0x2c47e8
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *) const; // slot +0x2C 0x2c4742
    virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x40 0x2cb2d8
    virtual void applyKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x48 0x2cb244
    virtual void applyValue(void *, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x70 0x2ca94e
    virtual void retrieveValue(void *, void *) const; // slot +0x8C 0x2c25f8

    static int getInstance(); // 0x2bac67
};
}}}
