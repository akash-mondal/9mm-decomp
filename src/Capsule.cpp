#include "game/Capsule.h"
#include "game/Sphere.h"
#include "glitch/scene/SViewFrustum.h"
#include "functions.h"
#include "glitch/core/vector3d.h"
#include "globals.h"
#include <cstdio>
extern unsigned int g_005597d4;

static unsigned int NextRand()
{
    g_005597d4 = g_005597d4 * 0x19660d + 0x3c6ef35f;
    return g_005597d4 >> 16;
}

static float Clamp01(float n)
{
    if (n < 0.0f) {
        n = 0.0f;
    }
    if (n < 1.0f) {
        return n;
    }
    return 1.0f;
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

    if (offsetSquared < radiusSquared) {
        spherePoint.X = closestPoint.X;
        spherePoint.Y = closestPoint.Y;
        spherePoint.Z = closestPoint.Z;
    } else {
        glitch::core::vector3df direction = offset;
        direction.normalize();
        const float pz = direction.Z * radius + sphere.m_unk_8;
        const float py = direction.Y * radius + sphere.m_unk_4;
        const float px = direction.X * radius + sphere.m_unk_0;
        spherePoint.X = px;
        spherePoint.Y = py;
        spherePoint.Z = pz;
    }

    const float totalRadius = m_unk_18 + sphere.m_unk_C;
    const float deltaZ = sphere.m_unk_8 - closestPoint.Z;
    const float deltaY = sphere.m_unk_4 - closestPoint.Y;
    const float deltaX = sphere.m_unk_0 - closestPoint.X;
    return deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ < totalRadius * totalRadius;
}

bool Sphere::TestFrustumIntersection(const glitch::scene::SViewFrustum &frustum,
                                     glitch::core::vector3df &midpoint) const
{
    const float radius = m_unk_C;
    const glitch::core::vector3df &center =
        *reinterpret_cast<const glitch::core::vector3df *>(this);
    const glitch::core::plane3df *planes = frustum.m_planes;

    for (int i = 5; i >= 0; --i) {
        const glitch::core::plane3df &plane = planes[i];
        const float distance = (plane.D - radius) + (center.X * plane.Normal.X + center.Y * plane.Normal.Y +
                               center.Z * plane.Normal.Z);
        if (distance > 0.0f)
            return false;
    }

    midpoint.X = center.X;
    midpoint.Y = center.Y;
    midpoint.Z = center.Z;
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

    const glitch::core::vector3df offset(
        closestPoint1.X - otherClosestPoint.X,
        closestPoint1.Y - otherClosestPoint.Y,
        closestPoint1.Z - otherClosestPoint.Z);
    const float offsetSquared = offset.X * offset.X + offset.Y * offset.Y + offset.Z * offset.Z;
    const float radius = other.m_unk_18 * 0.5f;

    glitch::core::vector3df result = closestPoint1;
    if (!(offsetSquared < radius * radius)) {
        glitch::core::vector3df direction = offset;
        direction.normalize();
        direction.X *= radius;
        direction.Y *= radius;
        direction.Z *= radius;
        result.X = direction.X + otherClosestPoint.X;
        result.Y = direction.Y + otherClosestPoint.Y;
        result.Z = direction.Z + otherClosestPoint.Z;
    }

    closestPoint2.X = result.X;
    closestPoint2.Y = result.Y;
    closestPoint2.Z = result.Z;

    const float totalRadius = m_unk_18 + other.m_unk_18;
    return distanceSquared <= totalRadius * totalRadius;
}

bool Capsule::TestFrustumIntersection(const glitch::scene::SViewFrustum &frustum,
                                      glitch::core::vector3df &midpoint) const
{
    const glitch::core::vector3df &start = *reinterpret_cast<const glitch::core::vector3df *>(this);
    const glitch::core::vector3df &end = m_unk_C;
    const glitch::core::plane3df *planes = frustum.m_planes;

    for (int i = 5; i >= 0; --i) {
        const glitch::core::plane3df plane = planes[i];
        const float offset = plane.D - m_unk_18;
        const float startDistance = start.X * plane.Normal.X + start.Y * plane.Normal.Y +
                                    start.Z * plane.Normal.Z + offset;
        if (startDistance < 0.0f) {
            const float endDistance = end.X * plane.Normal.X + end.Y * plane.Normal.Y +
                                      end.Z * plane.Normal.Z + offset;
            if (endDistance < 0.0f)
                return false;
        }
    }

    midpoint.Z = (start.Z + end.Z) * 0.5f;
    midpoint.Y = (start.Y + end.Y) * 0.5f;
    midpoint.X = (start.X + end.X) * 0.5f;
    return true;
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

bool Capsule::TestSphereIntersection(const Sphere &sphere, glitch::core::vector3df &vector3df2) const
{
    float amount;
    ClosestPointPointSegment(*reinterpret_cast<const glitch::core::vector3d<float> *>(this), m_unk_C, *reinterpret_cast<const glitch::core::vector3d<float> *>(&sphere), *&amount, vector3df2);
    float amount2 = m_unk_18 + sphere.m_unk_C;
    float amount3 = sphere.m_unk_8 - vector3df2.Z;
    float amount4 = sphere.m_unk_4 - vector3df2.Y;
    float amount5 = sphere.m_unk_0 - vector3df2.X;
    return (amount5 * amount5 + amount4 * amount4 + amount3 * amount3) < (amount2 * amount2);
}

float ClosestPointSegmentSegment(const glitch::core::vector3df &p1,
                                 const glitch::core::vector3df &q1,
                                 const glitch::core::vector3df &p2,
                                 const glitch::core::vector3df &q2,
                                 float &s,
                                 float &t,
                                 glitch::core::vector3df &c1,
                                 glitch::core::vector3df &c2)
{
    float d1x = q1.X - p1.X;
    float d1y = q1.Y - p1.Y;
    float d1z = q1.Z - p1.Z;

    float d2x = q2.X - p2.X;
    float d2y = q2.Y - p2.Y;
    float d2z = q2.Z - p2.Z;

    float rx = p1.X - p2.X;
    float ry = p1.Y - p2.Y;
    float rz = p1.Z - p2.Z;

    float a = d1x * d1x + d1y * d1y + d1z * d1z;
    float e = d2x * d2x + d2y * d2y + d2z * d2z;
    float f = d2x * rx + d2y * ry + d2z * rz;

    if (a <= 0.001f && e <= 0.001f) {
        s = 0.0f;
        t = 0.0f;
    } else if (a <= 0.001f) {
        s = 0.0f;
        t = Clamp01(f / e);
    } else {
        float c = d1x * rx + d1y * ry + d1z * rz;
        if (e <= 0.001f) {
            t = 0.0f;
            s = Clamp01(-c / a);
        } else {
            float b = d1x * d2x + d1y * d2y + d1z * d2z;
            float denom = a * e - b * b;
            if (denom != 0.0f) {
                s = Clamp01((b * f - c * e) / denom);
            } else {
                s = 0.0f;
            }
            t = b * s + f;
            if (t < 0.0f) {
                t = 0.0f;
                s = Clamp01(-c / a);
            } else if (t > e) {
                t = 1.0f;
                s = Clamp01((b - c) / a);
            } else {
                t = t / e;
            }
        }
    }

    c1.X = p1.X + d1x * s;
    c1.Y = p1.Y + d1y * s;
    c1.Z = p1.Z + d1z * s;

    c2.X = p2.X + d2x * t;
    c2.Y = p2.Y + d2y * t;
    c2.Z = p2.Z + d2z * t;

    float diffX = c1.X - c2.X;
    float diffY = c1.Y - c2.Y;
    float diffZ = c1.Z - c2.Z;
    return diffX * diffX + diffY * diffY + diffZ * diffZ;
}
