#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CAnimationTrackEx.h"

namespace glitch { namespace collada { namespace animation_track {
// size about 0x4 (never allocated alone)
struct CVector3dEx : glitch::collada::CAnimationTrackEx {
    virtual ~CVector3dEx(); // slot +0x00 0x2b4984
    virtual int getValueSize() const; // slot +0x08 0x2b427a
    virtual void getIdentityValue(void *) const; // slot +0x0C 0x2b4284
    virtual void getBlendedValue(void *, float *, int, void *) const; // slot +0x10 0x2b441e
    virtual void getAddedValue(void *, float *, int, void *) const; // slot +0x14 0x2b4296
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *) const; // slot +0x20 0x2b4866
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *) const; // slot +0x24 0x2b4696
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *) const; // slot +0x28 0x2b4722
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *) const; // slot +0x2C 0x2b45b4
    virtual void getBlendedValue(void *, float *, int, void *, float) const; // slot +0x30 0x2b44da
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *, float) const; // slot +0x38 0x2b493e
    virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *, float) const; // slot +0x3C 0x2b47d0
    virtual void applyValue(void *, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x70 0x2b4512

    static void getAddedValueEx(void *, float *, int, void *); // 0x2b4215
    static void getBlendedValueEx(void *, float *, int, void *); // 0x2b431c
    static void getBlendedValueEx(void *, float *, int, void *, float); // 0x2b4441
    static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, void *); // 0x2b4544
    static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *); // 0x2b45d7
    static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, void *); // 0x2b46dc
    static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, void *, float); // 0x2b473d
    static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, float, void *); // 0x2b47f3
    static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, float, void *, float); // 0x2b489e

    static int s_Instance; // 0x598720
};
}}}
SIZE_IS(glitch::collada::animation_track::CVector3dEx, 0x4); // estimated
