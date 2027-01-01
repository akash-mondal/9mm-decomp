// The sweep of the ellipsoid follows CSceneCollisionManager of Irrlicht 1.5
// (Copyright (C) 2002-2008 Nikolaus Gebhardt, zlib licence).
#include "game/CGlobalRootSceneNode.h"
#include "glitch/ps/PSConstants.h"
#include "game/CCollisionManager.h"
#include "game/Application.h"
#include "game/CBulletTime.h"
#include "game/CGameSettings.h"
#include "game/CCollisionComponent.h"
#include "game/CCollisionZone.h"
#include "game/CLevel.h"
#include "game/CZone.h"
#include "game/SCollisionTriangleInfo.h"
#include "game/SmoothValue.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/line3d.h"
#include "glitch/core/plane3d.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include <cfloat>
#include <cstdio>

#define COLLISION_MANAGER_FILE \
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Collisions/CollisionManager.cpp"

using glitch::core::aabbox3df;
using glitch::core::line3df;
using glitch::core::max_;
using glitch::core::min_;
using glitch::core::plane3df;
using glitch::core::triangle3df;
using glitch::core::vector3df;

void DebugRenderTriangle2(const glitch::core::triangle3df &, const glitch::video::SColor &);

bool CCollisionManager::s_changeSlidingPlane = false;

int dbgTriangles0 = 0;
int dbgTriangles1 = 0;
int dbgTriangles2 = 0;
int dbgTriangles3 = 0;

SmoothValue<float> _dbgTriangles0;
SmoothValue<float> _dbgTriangles1;
SmoothValue<float> _dbgTriangles2;
SmoothValue<float> _dbgTriangles3;

namespace {

const int MAX_RECURSION_DEPTH = 4;
const float VERY_CLOSE_DISTANCE = 0.05f;

FORCE_INLINE bool isZoneActive(CZone *zone)
{
    if (zone && zone->m_unk_8C <= 0)
        return false;
    return true;
}

FORCE_INLINE bool isZoneChecked(CZone *zone, CZone *const &forcedZone)
{
    if (zone && zone->m_unk_8C <= 0 && zone != forcedZone)
        return false;
    return true;
}

FORCE_INLINE void scaleTriangle(triangle3df &triangle, const vector3df &scale)
{
    triangle.pointA *= scale;
    triangle.pointB *= scale;
    triangle.pointC *= scale;
}

}

CCollisionManager::CCollisionManager()
    : m_zone(0)
{
    m_unk_A4.reserve(256);
    m_unk_B0.reserve(10);
    AddCollisionZone(0);
}

CCollisionManager::~CCollisionManager()
{
    m_unk_C.clear();
    for (std::vector<CCollisionZone *>::size_type i = 0; i < m_unk_18.size(); ++i)
        delete m_unk_18[i];
    m_unk_18.clear();
}

void CCollisionManager::ForceCheckZone(CZone *zone)
{
    m_zone = zone;
}

static inline const float &cminRef(const float &a, const float &b) { return (a > b) ? b : a; }
static inline const float &cmaxRef(const float &a, const float &b) { return (a > b) ? a : b; }
bool CCollisionManager::CollideRayWithZone(const vector3df &start, const vector3df &end, vector3df &hitPoint,
                                           triangle3df &hitTriangle, ECollisionTypes &collisionType,
                                           bool flag, int zoneIndex, bool frontFacingOnly)
{
    line3df line(start, end);
    bool found = false;
    vector3df direction = line.getVector();

    float minX = cminRef(end.X, start.X);
    float maxX = cmaxRef(end.X, start.X);
    float minY = cminRef(end.Y, start.Y);
    float maxY = cmaxRef(end.Y, start.Y);
    float minZ = cminRef(end.Z, start.Z);
    float maxZ = cmaxRef(end.Z, start.Z);

    vector3df intersection(0.0f, 0.0f, 0.0f);
    CCollisionZone *zone = m_unk_18[zoneIndex];

    for (CCollisionComponent **it = &*zone->m_unk_0.begin(); it != &*zone->m_unk_0.end(); ++it) {
        if (!(*it)->IsCollisionEnabled())
            continue;

        float nearest;
        float farthest;
        if (!(*it)->m_unk_10.intersectsWithSegment(line, nearest, farthest))
            continue;

        CCollisionComponent *component = *it;
        component->SelectColTris(line, m_unk_A4, flag);

        for (std::vector<int>::iterator index = m_unk_A4.begin(); index != m_unk_A4.end(); ++index) {
            ++dbgTriangles1;

            const triangle3df &triangle = component->m_unk_38[*index];
            if (triangle.pointA.X < minX && triangle.pointB.X < minX && triangle.pointC.X < minX)
                continue;
            if (triangle.pointA.X > maxX && triangle.pointB.X > maxX && triangle.pointC.X > maxX)
                continue;
            if (triangle.pointA.Y < minY && triangle.pointB.Y < minY && triangle.pointC.Y < minY)
                continue;
            if (triangle.pointA.Y > maxY && triangle.pointB.Y > maxY && triangle.pointC.Y > maxY)
                continue;
            if (triangle.pointA.Z < minZ && triangle.pointB.Z < minZ && triangle.pointC.Z < minZ)
                continue;
            if (triangle.pointA.Z > maxZ && triangle.pointB.Z > maxZ && triangle.pointC.Z > maxZ)
                continue;

            ++dbgTriangles2;
            if (frontFacingOnly && direction.dotProduct(component->m_unk_44[*index].m_unk_0) > 0.0f)
                continue;

            ++dbgTriangles3;
            if (triangle.getIntersectionWithLimitedLine(line, intersection)) {
                hitPoint = intersection;
                hitTriangle = triangle;
                collisionType = static_cast<ECollisionTypes>(component->m_unk_44[*index].m_unk_C);
                line.end = intersection;

                minX = min_(start.X, intersection.X);
                maxX = max_(start.X, intersection.X);
                minY = min_(start.Y, intersection.Y);
                maxY = max_(start.Y, intersection.Y);
                minZ = min_(start.Z, intersection.Z);
                maxZ = max_(start.Z, intersection.Z);
                found = true;
            }
        }
    }

    if (!found) {
        hitPoint = end;
        collisionType = static_cast<ECollisionTypes>(0);
    }
    return found;
}

int CCollisionManager::AddCollisionZone(CZone *zone)
{
    m_unk_18.push_back(new CCollisionZone(zone));
    return static_cast<int>(m_unk_18.size()) - 1;
}

int CCollisionManager::GetActiveZoneTriangleCount()
{
    int triangleCount = 0;
    int i = 0;
    const int zoneCount = m_unk_18.size();
    for (; i < zoneCount; ++i) {
        CCollisionZone *zone = m_unk_18[i];
        if (isZoneActive(zone->m_unk_C)) {
            for (CCollisionComponent **it = &*zone->m_unk_0.begin();
                 it != &*zone->m_unk_0.end(); ++it) {
                if ((*it)->IsCollisionEnabled())
                    triangleCount += (*it)->m_unk_38.size();
            }
        }
    }
    return triangleCount;
}

bool CCollisionManager::CollideRayWithWorld(const vector3df &start, const vector3df &end, vector3df &hitPoint,
                                            triangle3df &hitTriangle, ECollisionTypes &collisionType,
                                            bool flag, bool frontFacingOnly)
{
    line3df line(start, end);
    bool found = false;
    const int zoneCount = m_unk_18.size();
    for (int i = 0; i < zoneCount; ++i) {
        CZone *zone = m_unk_18[i]->m_unk_C;
        if (isZoneChecked(zone, m_zone)) {
            vector3df point;
            triangle3df triangle;
            ECollisionTypes type;
            if (CollideRayWithZone(line.start, line.end, point, triangle, type, flag, i, frontFacingOnly)) {
                hitPoint = point;
                hitTriangle = triangle;
                collisionType = type;
                line.end = point;
                found = true;
            }
        }
    }

    if (!found) {
        hitPoint = end;
        collisionType = static_cast<ECollisionTypes>(0);
    }
    return found;
}

void CCollisionManager::DrawActiveZoneTriangles()
{
    const int zoneCount = m_unk_18.size();
    for (int i = 0; i < zoneCount; ++i) {
        CCollisionZone *zone = m_unk_18[i];
        if (isZoneActive(zone->m_unk_C)) {
            for (CCollisionComponent **it = &*zone->m_unk_0.begin();
                 it != &*zone->m_unk_0.end(); ++it) {
                if (!(*it)->IsCollisionEnabled())
                    continue;
                CCollisionComponent *component = *it;
                std::vector<triangle3df>::iterator triangle = component->m_unk_38.begin();
                while (triangle != component->m_unk_38.end())
                    DebugRenderTriangle2(*triangle++, glitch::video::SColor(255, 255, 255, 255));
            }
        }
    }
}

bool CCollisionManager::CollideRayWithZones(const vector3df &start, const vector3df &end, vector3df &hitPoint,
                                            triangle3df &hitTriangle, ECollisionTypes &collisionType, bool flag,
                                            std::vector<CZone *> &zones, std::vector<vector3df> &points,
                                            bool frontFacingOnly)
{
    if (zones.size() != points.size())
        printf("assert %s failed(%d) %s\n", "zones.size() == points.size()", 0x3d2, COLLISION_MANAGER_FILE);

    for (int i = 0; i < zones.size(); ++i) {
        std::vector<int> zoneIndices;
        zoneIndices.push_back(0);
        zoneIndices.push_back(static_cast<int>(zones[i]->m_unk_C8));

        CZone *zone = zones[i];
        for (int j = 0; j < zone->m_unk_104.size(); ++j)
            zoneIndices.push_back(static_cast<int>(zone->m_unk_104[j]->m_unk_C8));

        line3df line;
        line.start = i == 0 ? start : points[i - 1];
        line.end = points[i];

        bool found = false;
        for (int j = 0; j < zoneIndices.size(); ++j) {
            vector3df point;
            triangle3df triangle;
            ECollisionTypes type;
            if (CollideRayWithZone(line.start, line.end, point, triangle, type, flag, zoneIndices[j],
                                   frontFacingOnly)) {
                hitPoint = point;
                hitTriangle = triangle;
                collisionType = type;
                line.end = point;
                found = true;
            }
        }
        if (found)
            return true;
    }

    hitPoint = end;
    collisionType = static_cast<ECollisionTypes>(0);
    return false;
}

void CCollisionManager::RemoveCollisionObject(int zoneIndex, CCollisionComponent *component)
{
    if (zoneIndex < 0)
        printf("assert %s failed(%d) %s\n", "zoneIndex >= 0", 0x6a, COLLISION_MANAGER_FILE);
    if (static_cast<unsigned int>(zoneIndex) >= m_unk_18.size())
        printf("assert %s failed(%d) %s\n", "zoneIndex < m_zones.size()", 0x6b, COLLISION_MANAGER_FILE);
    m_unk_18[zoneIndex]->RemoveCollisionObject(component);
}

void CCollisionManager::Debug()
{
    const int time = Application::GetInstance()->m_unk_70;

    CLevel::s_iDebugInfoCollTris0 = static_cast<int>(
        _dbgTriangles0.smooth(static_cast<float>(dbgTriangles0), time, 0.9f, 1000)->m_value);
    CLevel::s_iDebugInfoCollTris1 = static_cast<int>(
        _dbgTriangles1.smooth(static_cast<float>(dbgTriangles1), time, 0.9f, 1000)->m_value);
    CLevel::s_iDebugInfoCollTris2 = static_cast<int>(
        _dbgTriangles2.smooth(static_cast<float>(dbgTriangles2), time, 0.9f, 1000)->m_value);
    CLevel::s_iDebugInfoCollTris3 = static_cast<int>(
        _dbgTriangles3.smooth(static_cast<float>(dbgTriangles3), time, 0.9f, 1000)->m_value);

    dbgTriangles0 = 0;
    dbgTriangles1 = 0;
    dbgTriangles2 = 0;
    dbgTriangles3 = 0;
}

void CCollisionManager::AddCollisionObject(int zoneIndex, CCollisionComponent *component)
{
    if (zoneIndex < 0)
        printf("assert %s failed(%d) %s\n", "zoneIndex >= 0", 0x5e, COLLISION_MANAGER_FILE);
    if (static_cast<unsigned int>(zoneIndex) >= m_unk_18.size())
        printf("assert %s failed(%d) %s\n", "zoneIndex < m_zones.size()", 0x5f, COLLISION_MANAGER_FILE);
    m_unk_18[zoneIndex]->AddCollisionObject(component);
}

void CCollisionManager::CollideWithTriangles()
{
    const int triangleCount = m_unk_C.size();
    for (int i = 0; i != triangleCount; ++i) {
        const triangle3df &triangle = m_unk_C[i];
        const plane3df trianglePlane = triangle.getPlane();

        // only check front facing polygons
        if (trianglePlane.Normal.dotProduct(m_unk_44) > -0.005f)
            continue;

        float t1;
        float t0;
        bool embeddedInPlane = false;
        const float signedDistToTrianglePlane = trianglePlane.getDistanceTo(m_unk_68);
        float normalDotVelocity = trianglePlane.Normal.dotProduct(m_unk_38);

        if (glitch::core::iszero(normalDotVelocity)) {
            // the sphere moves parallel to the plane
            if (__builtin_fabsf(signedDistToTrianglePlane) >= 1.0f)
                continue;
            embeddedInPlane = true;
            t0 = 0.0f;
            t1 = 1.0f;
        } else {
            normalDotVelocity = glitch::core::reciprocal(normalDotVelocity);
            t0 = (-1.0f - signedDistToTrianglePlane) * normalDotVelocity;
            t1 = (1.0f - signedDistToTrianglePlane) * normalDotVelocity;
            if (t0 > t1) {
                const float tmp = t1;
                t1 = t0;
                t0 = tmp;
            }
            if (t0 > 1.0f || t1 < 0.0f)
                continue;
            t0 = glitch::core::clamp(t0, 0.0f, 1.0f);
            t1 = glitch::core::clamp(t1, 0.0f, 1.0f);
        }

        vector3df collisionPoint;
        bool foundCollision = false;
        float t = 1.0f;

        // the easy case: the sphere rests on the front side of the triangle
        if (!embeddedInPlane) {
            const vector3df planeIntersectionPoint = (m_unk_68 - trianglePlane.Normal) + (m_unk_38 * t0);
            if (triangle.isPointInsideFast(planeIntersectionPoint)) {
                foundCollision = true;
                t = t0;
                collisionPoint = planeIntersectionPoint;
            }
        }

        // otherwise sweep the sphere against the points and edges
        if (!foundCollision) {
            vector3df velocity = m_unk_38;
            vector3df base = m_unk_68;
            const float velocitySquaredLength = velocity.getLengthSQ();
            float a = velocitySquaredLength;
            float newT;

            float b = 2.0f * velocity.dotProduct(base - triangle.pointA);
            float c = (triangle.pointA - base).getLengthSQ() - 1.0f;
            if (GetLowestRoot(a, b, c, t, &newT)) {
                t = newT;
                foundCollision = true;
                collisionPoint = triangle.pointA;
            }
            if (!foundCollision) {
                b = 2.0f * velocity.dotProduct(base - triangle.pointB);
                c = (triangle.pointB - base).getLengthSQ() - 1.0f;
                if (GetLowestRoot(a, b, c, t, &newT)) {
                    t = newT;
                    foundCollision = true;
                    collisionPoint = triangle.pointB;
                }
            }
            if (!foundCollision) {
                b = 2.0f * velocity.dotProduct(base - triangle.pointC);
                c = (triangle.pointC - base).getLengthSQ() - 1.0f;
                if (GetLowestRoot(a, b, c, t, &newT)) {
                    t = newT;
                    foundCollision = true;
                    collisionPoint = triangle.pointC;
                }
            }

            // edge A - B
            vector3df edge = triangle.pointB - triangle.pointA;
            vector3df baseToVertex = triangle.pointA - base;
            float edgeSquaredLength = edge.getLengthSQ();
            float edgeDotVelocity = edge.dotProduct(velocity);
            float edgeDotBaseToVertex = edge.dotProduct(baseToVertex);
            a = edgeSquaredLength * -velocitySquaredLength + edgeDotVelocity * edgeDotVelocity;
            b = edgeSquaredLength * (2.0f * velocity.dotProduct(baseToVertex)) -
                2.0f * edgeDotVelocity * edgeDotBaseToVertex;
            c = edgeSquaredLength * (1.0f - baseToVertex.getLengthSQ()) + edgeDotBaseToVertex * edgeDotBaseToVertex;
            if (GetLowestRoot(a, b, c, t, &newT)) {
                const float f = (edgeDotVelocity * newT - edgeDotBaseToVertex) / edgeSquaredLength;
                if (f >= 0.0f && f <= 1.0f) {
                    t = newT;
                    foundCollision = true;
                    collisionPoint = triangle.pointA + (edge * f);
                }
            }

            // edge B - C
            edge = triangle.pointC - triangle.pointB;
            baseToVertex = triangle.pointB - base;
            edgeSquaredLength = edge.getLengthSQ();
            edgeDotVelocity = edge.dotProduct(velocity);
            edgeDotBaseToVertex = edge.dotProduct(baseToVertex);
            a = edgeSquaredLength * -velocitySquaredLength + edgeDotVelocity * edgeDotVelocity;
            b = edgeSquaredLength * (2.0f * velocity.dotProduct(baseToVertex)) -
                2.0f * edgeDotVelocity * edgeDotBaseToVertex;
            c = edgeSquaredLength * (1.0f - baseToVertex.getLengthSQ()) + edgeDotBaseToVertex * edgeDotBaseToVertex;
            if (GetLowestRoot(a, b, c, t, &newT)) {
                const float f = (edgeDotVelocity * newT - edgeDotBaseToVertex) / edgeSquaredLength;
                if (f >= 0.0f && f <= 1.0f) {
                    t = newT;
                    foundCollision = true;
                    collisionPoint = triangle.pointB + (edge * f);
                }
            }

            // edge C - A
            edge = triangle.pointA - triangle.pointC;
            baseToVertex = triangle.pointC - base;
            edgeSquaredLength = edge.getLengthSQ();
            edgeDotVelocity = edge.dotProduct(velocity);
            edgeDotBaseToVertex = edge.dotProduct(baseToVertex);
            a = edgeSquaredLength * -velocitySquaredLength + edgeDotVelocity * edgeDotVelocity;
            b = edgeSquaredLength * (2.0f * velocity.dotProduct(baseToVertex)) -
                2.0f * edgeDotVelocity * edgeDotBaseToVertex;
            c = edgeSquaredLength * (1.0f - baseToVertex.getLengthSQ()) + edgeDotBaseToVertex * edgeDotBaseToVertex;
            if (GetLowestRoot(a, b, c, t, &newT)) {
                const float f = (edgeDotVelocity * newT - edgeDotBaseToVertex) / edgeSquaredLength;
                if (f >= 0.0f && f <= 1.0f) {
                    t = newT;
                    foundCollision = true;
                    collisionPoint = triangle.pointC + (edge * f);
                }
            }
        }

        if (foundCollision) {
            const float distToCollision = t * m_unk_38.getLength();
            if (!m_unk_9C || distToCollision < m_unk_98) {
                m_unk_98 = distToCollision;
                m_unk_5C = collisionPoint;
                m_unk_9C = true;
                m_unk_74 = triangle;
                ++m_unk_A0;
                m_unk_B0.push_back(triangle);
            }
        }
    }
}

void CCollisionManager::CollideWithWorld(int depth, bool slide)
{
    if (depth > MAX_RECURSION_DEPTH || (depth > 0 && !slide)) {
        m_unk_50 = m_unk_2C;
        return;
    }

    CollideWithTriangles();
    if (!m_unk_9C) {
        m_unk_50 = m_unk_2C + m_unk_38;
        return;
    }

    const vector3df destinationPoint = m_unk_2C + m_unk_38;
    vector3df newBasePoint = m_unk_2C;
    vector3df slidePlaneNormal;

    if (m_unk_98 >= VERY_CLOSE_DISTANCE) {
        // move very close to the intersection, not to the exact point
        vector3df step = m_unk_38;
        step.setLength(m_unk_98 - VERY_CLOSE_DISTANCE);
        newBasePoint = m_unk_68 + step;
        step.normalize();
        m_unk_5C -= step * VERY_CLOSE_DISTANCE;
        slidePlaneNormal = (newBasePoint - m_unk_5C).normalize();
    } else if (s_changeSlidingPlane) {
        slidePlaneNormal = m_unk_74.getNormal().normalize();
    } else {
        slidePlaneNormal = (newBasePoint - m_unk_5C).normalize();
    }

    vector3df newVelocity = m_unk_38;
    if (slide) {
        const plane3df slidingPlane(m_unk_5C, slidePlaneNormal);
        const vector3df newDestinationPoint =
            destinationPoint - (slidePlaneNormal * slidingPlane.getDistanceTo(destinationPoint));
        newVelocity = newDestinationPoint - m_unk_5C;
    }

    if (newVelocity.getLength() < VERY_CLOSE_DISTANCE) {
        m_unk_50 = newBasePoint;
        return;
    }

    m_unk_2C = newBasePoint;
    m_unk_38 = newVelocity;
    m_unk_44 = newVelocity;
    m_unk_44.normalize();
    m_unk_68 = m_unk_2C;
    m_unk_9C = false;
    m_unk_98 = FLT_MAX;
    CollideWithWorld(depth + 1, slide);
}

void CCollisionManager::TransformCollisionTriangles(const vector3df &scale, const aabbox3df &bounds, bool flag)
{
    m_unk_C.resize(0);

    const int zoneCount = m_unk_18.size();
    for (int i = 0; i < zoneCount; ++i) {
        CCollisionZone *zone = m_unk_18[i];
        if (isZoneChecked(zone->m_unk_C, m_zone)) {
            for (std::vector<CCollisionComponent *>::iterator it = zone->m_unk_0.begin();
                 it != zone->m_unk_0.end(); ++it) {
                if (!(*it)->IsCollisionEnabled())
                    continue;

                CCollisionComponent *component = *it;
                component->SelectColTris(bounds, m_unk_A4, flag);
                for (std::vector<int>::iterator index = m_unk_A4.begin(); index != m_unk_A4.end(); ++index) {
                    ++dbgTriangles0;
                    m_unk_C.push_back(component->m_unk_38[*index]);
                    scaleTriangle(m_unk_C.back(), scale);
                }
            }
        }
    }
}

bool CCollisionManager::CollideCameraWithWorld(const vector3df &position, const vector3df &target, float radius,
                                               vector3df &result)
{
    vector3df start = position;
    float endX, endY, endZ;
    endZ = target.Z;
    endY = target.Y;
    endX = target.X;
    vector3df end(endX, endY, endZ);
    aabbox3df box(start, end);
    aabbox3df &bounds = box;
    bounds.repair();
    bounds.MinEdge -= vector3df(radius, radius, radius);
    bounds.MaxEdge += vector3df(radius, radius, radius);

    m_unk_A0 = 0;
    vector3df scale(1.0f / radius, 1.0f / radius, 1.0f / radius);
    TransformCollisionTriangles(scale, bounds, true);

    m_unk_9C = false;
    m_unk_98 = FLT_MAX;
    m_unk_2C = start * scale;
    m_unk_38 = (end - start) * scale;
    m_unk_44 = m_unk_38;
    m_unk_44.normalize();
    m_unk_68 = m_unk_2C;
    CollideWithWorld(0, false);

    result = m_unk_50 * radius;
    return true;
}

bool CCollisionManager::CollideEllipsoidWithWorld(const vector3df &position, const vector3df &target,
                                                  const vector3df &radius, vector3df &result, vector3df &groundNormal,
                                                  bool &falling, bool applyGravity, bool slide, bool flag)
{
    bool moving = true;
    if (position == target) {
        result = target;
        falling = false;
        moving = false;
        if (!applyGravity)
            return true;
    }

    float time = CBulletTime::GetInstance()->GetTimeDelta();
    if (radius.X == 0.0f || radius.Y == 0.0f || radius.Z == 0.0f)
        printf("assert %s failed(%d) %s\n", "radius.X != 0 && radius.Y != 0 && radius.Z != 0", 0x26b,
               COLLISION_MANAGER_FILE);

    vector3df scale(1.0f / radius.X, 1.0f / radius.Y, 1.0f / radius.Z);
    vector3df start = position;
    vector3df velocity = target - start;
    start.Z += radius.Z;

    vector3df center = start + velocity * 0.5f;
    const float reach = velocity.getLength() * 1.8f;
    aabbox3df bounds(center);
    bounds.MinEdge -= radius + reach;
    bounds.MaxEdge += radius + reach;

    m_unk_A0 = 0;
    TransformCollisionTriangles(scale, bounds, flag);

    m_unk_9C = false;
    m_unk_98 = FLT_MAX;
    m_unk_2C = start * scale;
    m_unk_38 = velocity * scale;
    m_unk_44 = m_unk_38;
    m_unk_44.normalize();
    m_unk_68 = m_unk_2C;
    m_unk_B0.clear();
    m_unk_C8 = false;
    if (moving)
        CollideWithWorld(0, slide);
    else
        m_unk_50 = m_unk_2C;

    if (m_unk_B0.size()) {
        vector3df scaledStart = start * scale;
        triangle3df &triangle = m_unk_B0.back();
        scaleTriangle(triangle, radius);
        m_unk_BC = triangle.getNormal().normalize();
        m_unk_C8 = true;

        if ((scaledStart - m_unk_50).getLength() < 0.01f) {
            // stuck: pull the ellipsoid out of the triangles below it
            const float maxShift = 20.0f * scale.Z;
            vector3df intersection;
            const int triangleCount = m_unk_B0.size();
            float shift = 0.0f;
            for (int i = 0; i < triangleCount; ++i) {
                plane3df plane = m_unk_B0[i].getPlane();
                vector3df top = m_unk_50;
                vector3df bottom = m_unk_50 - vector3df(0.0f, 0.0f, 1.0f);
                if (m_unk_B0[i].getIntersectionWithLimitedLine(line3df(top, bottom), intersection)) {
                    const float topDistance = plane.getDistanceTo(top);
                    const float bottomDistance = plane.getDistanceTo(bottom);
                    if (topDistance * bottomDistance < 0.0f && shift < maxShift) {
                        float step = maxShift - bottomDistance;
                        if (bottomDistance < step)
                            step = bottomDistance;
                        m_unk_50.Z -= step;
                        shift = step + shift;
                    }
                }
            }
        }
    }

    if (applyGravity) {
        const float fall = time * -9.8f * 0.04f;
        if (fall != 0.0f) {
            m_unk_A0 = 0;
            m_unk_9C = false;
            m_unk_98 = FLT_MAX;
            m_unk_2C = m_unk_50;
            m_unk_38 = vector3df(0.0f, 0.0f, fall) * scale;
            m_unk_44 = m_unk_38;
            m_unk_44.normalize();
            m_unk_68 = m_unk_2C;
            m_unk_B0.clear();
            CollideWithWorld(0, true);

            const int triangleCount = m_unk_B0.size();
            if (triangleCount) {
                for (int i = 0; i < triangleCount; ++i) {
                    triangle3df &triangle = m_unk_B0[i];
                    scaleTriangle(triangle, radius);
                    const vector3df &normal = triangle.getNormal().normalize();
                    if (i == 0)
                        groundNormal = normal;
                    else if (normal.Z > groundNormal.Z)
                        groundNormal = normal;
                }
                if (groundNormal == vector3df(0.0f, 0.0f, 0.0f))
                    groundNormal = vector3df(0.0f, 0.0f, 1.0f);
            } else {
                groundNormal = vector3df(0.0f, 0.0f, 1.0f);
            }
        }
    }

    result = m_unk_50 * radius;
    result.Z -= radius.Z;
    falling = m_unk_A0 == 0;
    return true;
}

bool CCollisionManager::GetLowestRoot(float a, float b, float c, float maxR, float *root)
{
    const float determinant = b * b - 4.0f * a * c;
    if (determinant < 0.0f)
        return false;

    const float sqrtD = sqrtf(determinant);
    float r1 = (-b - sqrtD) / (2 * a);
    float r2 = (-b + sqrtD) / (2 * a);
    if (r1 > r2) {
        const float tmp = r2;
        r2 = r1;
        r1 = tmp;
    }

    if (r1 > 0.0f && r1 < maxR) {
        *root = r1;
        return true;
    }

    // it is possible that we want r2 instead of r1
    if (r2 > 0.0f && r2 < maxR) {
        *root = r2;
        return true;
    }
    return false;
}
