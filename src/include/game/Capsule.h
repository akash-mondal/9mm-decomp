#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/line3d.h"
#include "glitch/core/vector3d.h"

// size about 0x1C (never allocated alone)
struct Capsule {
    Capsule() : m_unk_18(0.0f) {}
    Capsule(const glitch::core::vector3df &start, const glitch::core::vector3df &end, float radius)
        : m_unk_0(start), m_unk_C(end), m_unk_18(radius)
    {
    }

    bool TestSphereIntersection(const Sphere &, glitch::core::vector3df &) const; // 0x7c526
    bool TestCapsuleIntersection(const Capsule &) const; // 0x7c5ae
    bool TestFrustumIntersection(const glitch::scene::SViewFrustum &, glitch::core::vector3df &) const; // 0x7c628
    bool TestCapsuleIntersection(const Capsule &, glitch::core::vector3df &, glitch::core::vector3df &) const; // 0x7c724
    bool TestSphereIntersection(const Sphere &, glitch::core::vector3df &, glitch::core::vector3df &) const; // 0x7c8f2

    void SetLine(const glitch::core::line3df &line)
    {
        m_unk_0 = line.start;
        m_unk_C = line.end;
    }

    glitch::core::vector3df m_unk_0; // +0x0
    glitch::core::vector3df m_unk_C; // +0xC
    float m_unk_18; // +0x18
};
SIZE_IS(Capsule, 0x1C); // estimated
AT(Capsule, m_unk_0, 0x0);
AT(Capsule, m_unk_C, 0xC);
AT(Capsule, m_unk_18, 0x18);
