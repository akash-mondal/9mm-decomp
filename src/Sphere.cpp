#include "game/Sphere.h"
#include "glitch/scene/SViewFrustum.h"

bool Sphere::TestFrustumIntersection(const glitch::scene::SViewFrustum &frustum,
                                     glitch::core::vector3df &midpoint) const
{
    const float radius = m_unk_C;
    const glitch::core::vector3df &center =
        *reinterpret_cast<const glitch::core::vector3df *>(this);
    const glitch::core::plane3df *planes = &frustum.m_unk_C;

    for (int i = 5; i >= 0; --i) {
        const glitch::core::plane3df &plane = planes[i];
        const float offset = plane.D - radius;
        const float distance = center.X * plane.Normal.X + center.Y * plane.Normal.Y +
                               center.Z * plane.Normal.Z + offset;
        if (distance > 0.0f)
            return false;
    }

    midpoint.X = center.X;
    midpoint.Y = center.Y;
    midpoint.Z = center.Z;
    return true;
}
