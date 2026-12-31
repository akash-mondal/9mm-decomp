#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size about 0x10 (never allocated alone)
struct Sphere {
    Sphere() {}
    Sphere(const glitch::core::vector3df &center, float radius)
        : m_unk_0(center.X), m_unk_4(center.Y), m_unk_8(center.Z), m_unk_C(radius)
    {
    }
    bool TestFrustumIntersection(const glitch::scene::SViewFrustum &, glitch::core::vector3df &) const; // 0x7c876

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
};
SIZE_IS(Sphere, 0x10); // estimated
AT(Sphere, m_unk_0, 0x0);
AT(Sphere, m_unk_C, 0xC);
