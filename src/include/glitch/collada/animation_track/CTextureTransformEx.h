#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CAnimationTrackEx.h"

namespace glitch { namespace collada { namespace animation_track {
// size about 0x4 (never allocated alone)
struct CTextureTransformEx : glitch::collada::CAnimationTrackEx {
    struct SData;
    // size about 0x14 (never allocated alone)
    struct SData {

        float m_unk_0; // +0x0
        float m_unk_4; // +0x4
        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        float m_unk_10; // +0x10
    };
    HEADER_INLINE virtual ~CTextureTransformEx(); // slot +0x00 0x2b4162
    HEADER_INLINE virtual int getValueSize() const; // slot +0x08 0x2b396c
    HEADER_INLINE virtual void getIdentityValue(void *) const; // slot +0x0C 0x2b3976
    HEADER_INLINE virtual void getBlendedValue(void *, float *, int, void *) const; // slot +0x10 0x2b3994
    HEADER_INLINE virtual void getAddedValue(void *, float *, int, void *) const; // slot +0x14 0x2b39b8
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, float, void *) const; // slot +0x20 0x2b39dc
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *) const; // slot +0x24 0x2b39e8
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, void *) const; // slot +0x28 0x2b39e2
    HEADER_INLINE virtual void getKeyBasedValue(const glitch::collada::SAnimationAccessor &, int, int, void *) const; // slot +0x2C 0x2b39ee
    HEADER_INLINE virtual void getValue(const glitch::collada::SAnimationAccessor &, int, void *, int &, bool) const; // slot +0x68 0x2b4080
    HEADER_INLINE virtual void applyValue(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *, int &, bool) const; // slot +0x6C 0x2b411a
    HEADER_INLINE virtual void applyValue(void *, void *, glitch::collada::animation_track::CApplicatorInfo *) const; // slot +0x70 0x2b3b8e
    HEADER_INLINE virtual void getValue(const glitch::collada::SAnimationAccessor &, int, int, void *, int &, bool) const; // slot +0x74 0x2b3eaa
    HEADER_INLINE virtual void retrieveValue(void *, void *) const; // slot +0x8C 0x2b3966
    HEADER_INLINE virtual void applyBlendedValue(void *, float *, int, void *) const; // slot +0x90 0x2b3c8e
    HEADER_INLINE virtual void applyAddedValue(void *, float *, int, void *) const; // slot +0x94 0x2b3cb2

    HEADER_INLINE static void getBlendedValueEx(void *, float *, int, void *); // 0x2b38bb
    HEADER_INLINE static void applyValueEx(void *, glitch::collada::animation_track::CTextureTransformEx::SData &, glitch::collada::animation_track::CApplicatorInfo *); // 0x2b3afa
    HEADER_INLINE static void applyBlendedValueEx(void *, float *, int, void *); // 0x2b3ba4
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, int, void *); // 0x2b3cd5
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, int, int, float, void *); // 0x2b3d09
    HEADER_INLINE static void getValueEx(const glitch::collada::SAnimationAccessor &, int, int, void *, int &, bool); // 0x2b3d52
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, void *); // 0x2b3ef1
    HEADER_INLINE static void getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &, int, int, int, float, void *); // 0x2b3f1b
    HEADER_INLINE static void getValueEx(const glitch::collada::SAnimationAccessor &, int, void *, int &, bool); // 0x2b3f5c
    HEADER_INLINE static void applyValueEx(const glitch::collada::SAnimationAccessor &, int, void *, glitch::collada::animation_track::CApplicatorInfo *, int &, bool); // 0x2b40b9

    static CTextureTransformEx s_Instance; // 0x59871c
};
}}}
SIZE_IS(glitch::collada::animation_track::CTextureTransformEx, 0x4); // estimated
SIZE_IS(glitch::collada::animation_track::CTextureTransformEx::SData, 0x14); // estimated
AT(glitch::collada::animation_track::CTextureTransformEx::SData, m_unk_0, 0x0);
AT(glitch::collada::animation_track::CTextureTransformEx::SData, m_unk_8, 0x8);
AT(glitch::collada::animation_track::CTextureTransformEx::SData, m_unk_10, 0x10);
