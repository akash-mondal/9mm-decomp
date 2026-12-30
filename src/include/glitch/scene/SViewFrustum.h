#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/detail/CMatrix4Base.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace scene {
// size 0x21C
struct SViewFrustum {
    HEADER_INLINE SViewFrustum(const glitch::scene::SViewFrustum &); // 0x2c92a
    HEADER_INLINE SViewFrustum(); // 0x2ca5e
    HEADER_INLINE bool intersectsWithoutBoxTest3(const glitch::core::aabbox3df &) const; // 0x1c8484
    HEADER_INLINE bool intersects(const glitch::core::aabbox3df &) const; // 0x1c863c
    HEADER_INLINE bool intersects3(const glitch::core::aabbox3df &) const; // 0x1c8f14
    HEADER_INLINE void setTransformState(glitch::video::E_TRANSFORMATION_STATE); // 0x33ca78
    HEADER_INLINE void recalculateBoundingBox(); // 0x33cd36
    HEADER_INLINE void setFrom(const glitch::core::matrix4 &); // 0x33d1a8

    FORCE_INLINE glitch::core::vector3df getFarLeftUp() const { glitch::core::vector3df p; m_unk_C.getIntersectionWithPlanes(m_unk_5C, m_unk_2C, p); return p; }
    FORCE_INLINE glitch::core::vector3df getFarLeftDown() const { glitch::core::vector3df p; m_unk_C.getIntersectionWithPlanes(m_unk_4C, m_unk_2C, p); return p; }
    FORCE_INLINE glitch::core::vector3df getFarRightUp() const { glitch::core::vector3df p; m_unk_C.getIntersectionWithPlanes(m_unk_5C, m_unk_3C, p); return p; }
    FORCE_INLINE glitch::core::vector3df getFarRightDown() const { glitch::core::vector3df p; m_unk_C.getIntersectionWithPlanes(m_unk_4C, m_unk_3C, p); return p; }

    glitch::core::vector3df m_unk_0; // +0x0
    glitch::core::plane3df m_unk_C; // +0xC
    glitch::core::plane3df m_unk_1C; // +0x1C
    glitch::core::plane3df m_unk_2C; // +0x2C
    glitch::core::plane3df m_unk_3C; // +0x3C
    glitch::core::plane3df m_unk_4C; // +0x4C
    glitch::core::plane3df m_unk_5C; // +0x5C
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
    float m_unk_7C; // +0x7C
    float m_unk_80; // +0x80
    glitch::core::detail::CMatrix4Base<float> m_unk_84; // +0x84
    glitch::core::detail::CMatrix4Base<float> m_unk_C8; // +0xC8
    glitch::core::detail::CMatrix4Base<float> m_unk_10C; // +0x10C
    glitch::core::detail::CMatrix4Base<float> m_unk_150; // +0x150
    glitch::core::matrix4 m_unk_194; // +0x194
    glitch::core::detail::CMatrix4Base<float> m_unk_1D8; // +0x1D8
};
}}
SIZE_IS(glitch::scene::SViewFrustum, 0x21C);
AT(glitch::scene::SViewFrustum, m_unk_0, 0x0);
AT(glitch::scene::SViewFrustum, m_unk_6C, 0x6C);
AT(glitch::scene::SViewFrustum, m_unk_1D8, 0x1D8);
