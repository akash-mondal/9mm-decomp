#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/IAnimationTrackEx.h"

namespace glitch { namespace collada {
// size about 0x4 (never allocated alone)
struct CAnimationTrackEx : glitch::collada::IAnimationTrackEx {
    HEADER_INLINE virtual ~CAnimationTrackEx() HEADER_EMPTY_BODY // slot +0x00 0x2b3552
    virtual void getValue(const glitch::collada::SAnimationAccessor &, int, void *, bool) const; // slot +0x60 0x2b346e
    virtual void applyValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *, bool) const; // slot +0x64 0x2b3312
    virtual void getValue(const glitch::collada::SAnimationAccessor &, int, void *, int &, bool) const; // slot +0x68 0x2b2fe2
    virtual void applyValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *, int &, bool) const; // slot +0x6C 0x2b2e66
    virtual void applyValue(void *, void *, glitch::collada::animation_track::CApplicatorInfo *) const = 0; // slot +0x70
    virtual void getValue(const glitch::collada::SAnimationAccessor &, int, int, void *, int &, bool) const; // slot +0x74 0x2b3170
    virtual void getValue(const glitch::collada::SAnimationAccessor &, int, void *, float, bool) const; // slot +0x78 0x2b33bc
    virtual void getValue(const glitch::collada::SAnimationAccessor &, int, void *, int &, float, bool) const; // slot +0x7C 0x2b2f20
    virtual void applyValue(const glitch::collada::SAnimationAccessor &, int, int, void *, glitch::collada::animation_track::CApplicatorInfo *, int &, bool) const; // slot +0x80 0x2b308e
    virtual void applyValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *, float, bool) const; // slot +0x84 0x2b3252
    virtual void applyValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *, int &, float, bool) const; // slot +0x88 0x2b2d96
    HEADER_INLINE virtual void retrieveValue(void *, void *) const; // slot +0x8C 0x2b350a
};
}}
SIZE_IS(glitch::collada::CAnimationTrackEx, 0x4); // estimated
