#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/detail/CMatrix4Base.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace scene {
// size 0x21C
struct SViewFrustum {
    enum { PLANE_FAR, PLANE_NEAR, PLANE_LEFT, PLANE_RIGHT, PLANE_BOTTOM, PLANE_TOP, PLANE_COUNT };
    enum { MATRIX_VIEW, MATRIX_WORLD, MATRIX_PROJECTION, MATRIX_VIEW_PROJECTION, MATRIX_VIEW_INVERSE, MATRIX_WORLD_VIEW_PROJECTION, MATRIX_COUNT };

    HEADER_IMPLICIT(HEADER_INLINE SViewFrustum(const glitch::scene::SViewFrustum &);) // 0x2c92a
    HEADER_INLINE SViewFrustum(); // 0x2ca5e
    HEADER_INLINE bool intersectsWithoutBoxTest3(const glitch::core::aabbox3df &) const; // 0x1c8484
    HEADER_INLINE bool intersects(const glitch::core::aabbox3df &) const; // 0x1c863c
    HEADER_INLINE bool intersects3(const glitch::core::aabbox3df &) const; // 0x1c8f14
    HEADER_INLINE void setTransformState(glitch::video::E_TRANSFORMATION_STATE); // 0x33ca78
    HEADER_INLINE void recalculateBoundingBox(); // 0x33cd36
    HEADER_INLINE void setFrom(const glitch::core::matrix4 &); // 0x33d1a8

    FORCE_INLINE glitch::core::vector3df getFarLeftUp() const { glitch::core::vector3df p; m_planes[PLANE_FAR].getIntersectionWithPlanes(m_planes[PLANE_TOP], m_planes[PLANE_LEFT], p); return p; }
    FORCE_INLINE glitch::core::vector3df getFarLeftDown() const { glitch::core::vector3df p; m_planes[PLANE_FAR].getIntersectionWithPlanes(m_planes[PLANE_BOTTOM], m_planes[PLANE_LEFT], p); return p; }
    FORCE_INLINE glitch::core::vector3df getFarRightUp() const { glitch::core::vector3df p; m_planes[PLANE_FAR].getIntersectionWithPlanes(m_planes[PLANE_TOP], m_planes[PLANE_RIGHT], p); return p; }
    FORCE_INLINE glitch::core::vector3df getFarRightDown() const { glitch::core::vector3df p; m_planes[PLANE_FAR].getIntersectionWithPlanes(m_planes[PLANE_BOTTOM], m_planes[PLANE_RIGHT], p); return p; }

    typedef glitch::core::plane3df Planes[6];
    FORCE_INLINE const Planes &getPlanes() const { return m_planes; }

    glitch::core::vector3df m_unk_0; // +0x0
    glitch::core::plane3df m_planes[PLANE_COUNT]; // +0xC
    glitch::core::aabbox3df m_unk_6C; // +0x6C
    glitch::core::matrix4 m_matrices[MATRIX_COUNT]; // +0x84
};
}}
SIZE_IS(glitch::scene::SViewFrustum, 0x21C);
AT(glitch::scene::SViewFrustum, m_unk_0, 0x0);
AT(glitch::scene::SViewFrustum, m_unk_6C, 0x6C);
