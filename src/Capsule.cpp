#include "game/Capsule.h"
#include "game/Sphere.h"
#include "glitch/scene/SViewFrustum.h"
#include "functions.h"

bool Capsule::TestSphereIntersection(const Sphere &sphere, glitch::core::vector3df &closestPoint) const
{
    const glitch::core::vector3df &start = *reinterpret_cast<const glitch::core::vector3df *>(this);
    const glitch::core::vector3df &sphereCenter = *reinterpret_cast<const glitch::core::vector3df *>(&sphere);
    float segmentParameter;
    ClosestPointPointSegment(start, m_unk_C, sphereCenter,
                             segmentParameter, closestPoint);

    const float radius = m_unk_18 + sphere.m_unk_C;
    const float deltaX = sphere.m_unk_0 - closestPoint.X;
    const float deltaY = sphere.m_unk_4 - closestPoint.Y;
    const float deltaZ = sphere.m_unk_8 - closestPoint.Z;
    return deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ < radius * radius;
}

bool Capsule::TestCapsuleIntersection(const Capsule &other) const
{
    const glitch::core::vector3df &start = *reinterpret_cast<const glitch::core::vector3df *>(this);
    const glitch::core::vector3df &otherStart = *reinterpret_cast<const glitch::core::vector3df *>(&other);
    glitch::core::vector3df closestPoint1(0.0f, 0.0f, 0.0f);
    glitch::core::vector3df closestPoint2(0.0f, 0.0f, 0.0f);
    float parameter1;
    float parameter2;
    const float distanceSquared = ClosestPointSegmentSegment(
        start, m_unk_C, otherStart, other.m_unk_C, parameter1, parameter2, closestPoint1, closestPoint2);

    const float radius = m_unk_18 + other.m_unk_18;
    return distanceSquared <= radius * radius;
}

bool Capsule::TestFrustumIntersection(const glitch::scene::SViewFrustum &frustum,
                                      glitch::core::vector3df &midpoint) const
{
    const float radius = m_unk_18;
    const glitch::core::vector3df &start = *reinterpret_cast<const glitch::core::vector3df *>(this);
    const glitch::core::vector3df &end = m_unk_C;
    const glitch::core::plane3df *planes = &frustum.m_unk_C;

    for (int i = 5; i >= 0; --i) {
        const glitch::core::plane3df &plane = planes[i];
        const float offset = plane.D - radius;
        const float startDistance = start.X * plane.Normal.X + start.Y * plane.Normal.Y +
                                    start.Z * plane.Normal.Z + offset;
        const float endDistance = end.X * plane.Normal.X + end.Y * plane.Normal.Y +
                                  end.Z * plane.Normal.Z + offset;
        if (startDistance < 0.0f && endDistance < 0.0f)
            return false;
    }

    const float midpointX = (start.X + end.X) * 0.5f;
    const float midpointY = (start.Y + end.Y) * 0.5f;
    const float midpointZ = (start.Z + end.Z) * 0.5f;
    midpoint.X = midpointX;
    midpoint.Y = midpointY;
    midpoint.Z = midpointZ;
    return true;
}

bool Capsule::TestCapsuleIntersection(const Capsule &other, glitch::core::vector3df &closestPoint1,
                                      glitch::core::vector3df &closestPoint2) const
{
    const glitch::core::vector3df &start = *reinterpret_cast<const glitch::core::vector3df *>(this);
    const glitch::core::vector3df &otherStart = *reinterpret_cast<const glitch::core::vector3df *>(&other);
    glitch::core::vector3df otherClosestPoint(0.0f, 0.0f, 0.0f);
    float parameter1;
    float parameter2;
    const float distanceSquared = ClosestPointSegmentSegment(
        start, m_unk_C, otherStart, other.m_unk_C, parameter1, parameter2, closestPoint1, otherClosestPoint);

    const float radius = other.m_unk_18 * 0.5f;
    const float radiusSquared = radius * radius;
    const glitch::core::vector3df offset(
        closestPoint1.X - otherClosestPoint.X,
        closestPoint1.Y - otherClosestPoint.Y,
        closestPoint1.Z - otherClosestPoint.Z);
    const float offsetSquared = offset.X * offset.X + offset.Y * offset.Y + offset.Z * offset.Z;

    glitch::core::vector3df result = closestPoint1;
    if (!(offsetSquared < radiusSquared)) {
        glitch::core::vector3df direction = offset;
        direction.normalize();
        result.X = direction.X * radius + otherClosestPoint.X;
        result.Y = direction.Y * radius + otherClosestPoint.Y;
        result.Z = direction.Z * radius + otherClosestPoint.Z;
    }

    closestPoint2.X = result.X;
    closestPoint2.Y = result.Y;
    closestPoint2.Z = result.Z;

    const float totalRadius = m_unk_18 + other.m_unk_18;
    return distanceSquared <= totalRadius * totalRadius;
}

bool Capsule::TestSphereIntersection(const Sphere &sphere, glitch::core::vector3df &closestPoint,
                                     glitch::core::vector3df &spherePoint) const
{
    const glitch::core::vector3df &start = *reinterpret_cast<const glitch::core::vector3df *>(this);
    const glitch::core::vector3df &sphereCenter = *reinterpret_cast<const glitch::core::vector3df *>(&sphere);
    float segmentParameter;
    ClosestPointPointSegment(start, m_unk_C, sphereCenter,
                             segmentParameter, closestPoint);

    const float radius = sphere.m_unk_C * 0.5f;
    const float radiusSquared = radius * radius;
    const glitch::core::vector3df offset(
        closestPoint.X - sphere.m_unk_0,
        closestPoint.Y - sphere.m_unk_4,
        closestPoint.Z - sphere.m_unk_8);
    const float offsetSquared = offset.X * offset.X + offset.Y * offset.Y + offset.Z * offset.Z;

    glitch::core::vector3df result = closestPoint;
    if (!(offsetSquared < radiusSquared)) {
        glitch::core::vector3df direction = offset;
        direction.normalize();
        result.X = direction.X * radius + sphere.m_unk_0;
        result.Y = direction.Y * radius + sphere.m_unk_4;
        result.Z = direction.Z * radius + sphere.m_unk_8;
    }

    spherePoint.X = result.X;
    spherePoint.Y = result.Y;
    spherePoint.Z = result.Z;

    const float totalRadius = m_unk_18 + sphere.m_unk_C;
    const float deltaX = sphere.m_unk_0 - closestPoint.X;
    const float deltaY = sphere.m_unk_4 - closestPoint.Y;
    const float deltaZ = sphere.m_unk_8 - closestPoint.Z;
    return deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ < totalRadius * totalRadius;
}
