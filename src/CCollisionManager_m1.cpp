#include "game/CCollisionManager.h"
#include "game/CCollisionComponent.h"
#include "game/CCollisionZone.h"
#include "game/CZone.h"
#include "game/SCollisionTriangleInfo.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/line3d.h"

extern int _dbgTriangles0;
extern int _dbgTriangles1;
extern int _dbgTriangles2;
extern int _dbgTriangles3;

namespace std {

template <>
void vector<int>::reserve(vector<int>::size_type) __attribute__((noinline));

template <>
void vector<glitch::core::triangle3df>::reserve(
    vector<glitch::core::triangle3df>::size_type) __attribute__((noinline));

}

template <>
void std::vector<int>::push_back(const int&) __attribute__((noinline));
template <>
std::vector<int>::~vector() __attribute__((noinline));
template <>
void std::vector<glitch::core::triangle3df>::resize(
    std::vector<glitch::core::triangle3df>::size_type,
    glitch::core::triangle3df) __attribute__((noinline));

bool CCollisionManager::CollideRayWithZone(
    const glitch::core::vector3df& start,
    const glitch::core::vector3df& end,
    glitch::core::vector3df& hitPoint,
    glitch::core::triangle3df& hitTriangle,
    ECollisionTypes& collisionType,
    bool flag,
    int zoneIndex,
    bool directionCheck)
{
    glitch::core::line3df segment;
    segment.start = start;
    segment.end = end;

    const float deltaZ = segment.end.Z - segment.start.Z;
    const float deltaY = segment.end.Y - segment.start.Y;
    const float deltaX = segment.end.X - segment.start.X;

    float minX;
    float maxX;
    if (segment.start.X < segment.end.X) {
        minX = segment.start.X;
        maxX = segment.end.X;
    } else {
        minX = segment.end.X;
        maxX = segment.start.X;
    }

    float minY;
    float maxY;
    if (segment.start.Y < segment.end.Y) {
        minY = segment.start.Y;
        maxY = segment.end.Y;
    } else {
        minY = segment.end.Y;
        maxY = segment.start.Y;
    }

    float minZ;
    float maxZ;
    if (segment.start.Z < segment.end.Z) {
        minZ = segment.start.Z;
        maxZ = segment.end.Z;
    } else {
        minZ = segment.end.Z;
        maxZ = segment.start.Z;
    }

    glitch::core::vector3df intersection(0.0f, 0.0f, 0.0f);
    CCollisionZone* collisionZone = m_unk_18[zoneIndex];
    bool found = false;

    for (std::vector<CCollisionComponent*>::iterator it = collisionZone->m_unk_0.begin();
         it != collisionZone->m_unk_0.end(); ++it) {
        CCollisionComponent* component = *it;
        if (!component->IsCollisionEnabled()) {
            continue;
        }

        const glitch::core::aabbox3df& bounds =
            *reinterpret_cast<const glitch::core::aabbox3df*>(&component->m_unk_10);
        float nearT;
        float farT;
        if (!bounds.intersectsWithSegment(segment, nearT, farT)) {
            continue;
        }

        component->SelectColTris(segment, m_unk_A4, flag);

        for (std::vector<int>::iterator indexIt = m_unk_A4.begin();
             indexIt != m_unk_A4.end(); ++indexIt) {
            ++_dbgTriangles1;

            const int triangleIndex = *indexIt;
            const glitch::core::triangle3df& triangle = component->m_unk_38[triangleIndex];

            const bool overlapsBounds =
                (!(triangle.pointA.X < minX) || !(triangle.pointB.X < minX) ||
                 !(triangle.pointC.X < minX)) &&
                (!(maxX < triangle.pointA.X) || !(maxX < triangle.pointB.X) ||
                 !(maxX < triangle.pointC.X)) &&
                (!(triangle.pointA.Y < minY) || !(triangle.pointB.Y < minY) ||
                 !(triangle.pointC.Y < minY)) &&
                (!(maxY < triangle.pointA.Y) || !(maxY < triangle.pointB.Y) ||
                 !(maxY < triangle.pointC.Y)) &&
                (!(triangle.pointA.Z < minZ) || !(triangle.pointB.Z < minZ) ||
                 !(triangle.pointC.Z < minZ)) &&
                (!(maxZ < triangle.pointA.Z) || !(maxZ < triangle.pointB.Z) ||
                 !(maxZ < triangle.pointC.Z));
            if (!overlapsBounds) {
                continue;
            }

            ++_dbgTriangles2;
            if (directionCheck) {
                const SCollisionTriangleInfo& info = component->m_unk_44[triangleIndex];
                const float directionDot =
                    deltaX * info.m_unk_0 + deltaY * info.m_unk_4 + deltaZ * info.m_unk_8;
                if (0.0f < directionDot) {
                    continue;
                }
            }

            ++_dbgTriangles3;
            if (!triangle.getIntersectionWithLimitedLine(segment, intersection)) {
                continue;
            }

            hitPoint = intersection;
            hitTriangle = triangle;
            collisionType = static_cast<ECollisionTypes>(
                component->m_unk_44[triangleIndex].m_unk_C);
            segment.end = intersection;

            if (segment.start.X < intersection.X) {
                minX = segment.start.X;
                maxX = intersection.X;
            } else {
                minX = intersection.X;
                maxX = segment.start.X;
            }

            if (segment.start.Y < intersection.Y) {
                minY = segment.start.Y;
                maxY = intersection.Y;
            } else {
                minY = intersection.Y;
                maxY = segment.start.Y;
            }

            if (segment.start.Z < intersection.Z) {
                minZ = segment.start.Z;
                maxZ = intersection.Z;
            } else {
                minZ = intersection.Z;
                maxZ = segment.start.Z;
            }

            found = true;
        }
    }

    if (!found) {
        hitPoint = end;
        collisionType = static_cast<ECollisionTypes>(0);
    }

    return found;
}

bool CCollisionManager::CollideRayWithWorld(
    const glitch::core::vector3df& start,
    const glitch::core::vector3df& end,
    glitch::core::vector3df& hitPoint,
    glitch::core::triangle3df& hitTriangle,
    ECollisionTypes& collisionType,
    bool flag,
    bool secondFlag)
{
    glitch::core::vector3df rayStart = start;
    glitch::core::vector3df rayEnd = end;
    const int zoneCount = static_cast<int>(m_unk_18.size());
    bool found = false;

    for (int i = 0; i < zoneCount; ++i) {
        CZone* zone = m_unk_18[i]->m_unk_C;
        if (zone == 0 || zone->m_unk_8C > 0 || zone == m_zone) {
            glitch::core::vector3df point(0.0f, 0.0f, 0.0f);
            glitch::core::triangle3df triangle = {};
            ECollisionTypes type;
            if (CollideRayWithZone(rayStart, rayEnd, point, triangle, type, flag, i, secondFlag)) {
                hitPoint = point;
                hitTriangle = triangle;
                collisionType = type;
                rayEnd = point;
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

int CCollisionManager::CollideRayWithZones(
    const glitch::core::vector3df& start,
    const glitch::core::vector3df& end,
    glitch::core::vector3df& hitPoint,
    glitch::core::triangle3df& hitTriangle,
    ECollisionTypes& collisionType,
    bool flag,
    std::vector<CZone*>& zones,
    std::vector<glitch::core::vector3df>& points,
    bool finalFlag)
{
    if (zones.size() != points.size()) {
        printf("assert %s failed(%d) %s\n",
               "zones.size() == points.size()",
               0x3d2,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Collisions/CollisionManager.cpp");
    }

    for (unsigned int i = 0; i < zones.size(); ++i) {
        std::vector<int> indices;
        int defaultZone = 0;
        indices.push_back(defaultZone);

        CZone* zone = zones[i];
        const int zoneCollisionIndex = zone->m_unk_C8;
        indices.push_back(zoneCollisionIndex);

        for (std::vector<CZone*>::iterator it = zone->m_unk_104.begin();
             it != zone->m_unk_104.end(); ++it) {
            CZone* childZone = *it;
            const int childCollisionIndex = childZone->m_unk_C8;
            indices.push_back(childCollisionIndex);
        }

        glitch::core::line3df segment;
        if (i == 0) {
            segment.start = start;
        } else {
            segment.start = points[i - 1];
        }
        segment.end = points[i];

        bool found = false;
        for (std::vector<int>::iterator it = indices.begin(); it != indices.end(); ++it) {
            glitch::core::vector3df point(0.0f, 0.0f, 0.0f);
            glitch::core::triangle3df triangle = {};
            ECollisionTypes type;
            if (CollideRayWithZone(segment.start, segment.end, point, triangle, type,
                                   flag, *it, finalFlag)) {
                hitPoint = point;
                hitTriangle = triangle;
                collisionType = type;
                segment.end = point;
                found = true;
            }
        }

        if (found) {
            return 1;
        }
    }

    hitPoint = end;
    collisionType = static_cast<ECollisionTypes>(0);
    return 0;
}

#pragma clang optimize off
CCollisionManager::CCollisionManager()
{
    m_zone = 0;
    m_unk_2C = 0.0f;
    m_unk_30 = 0.0f;
    m_unk_34 = 0.0f;
    m_unk_38 = 0.0f;
    m_unk_3C = 0.0f;
    m_unk_40 = 0.0f;
    m_unk_44.X = 0.0f;
    m_unk_44.Y = 0.0f;
    m_unk_44.Z = 0.0f;
    m_unk_50 = 0.0f;
    m_unk_54 = 0.0f;
    m_unk_58 = 0.0f;
    m_unk_5C = 0.0f;
    m_unk_60 = 0.0f;
    m_unk_64 = 0.0f;
    m_unk_68 = 0.0f;
    m_unk_6C = 0.0f;
    m_unk_70 = 0.0f;
    m_unk_74.pointA.X = 0.0f;
    m_unk_74.pointA.Y = 0.0f;
    m_unk_74.pointA.Z = 0.0f;
    m_unk_74.pointB.X = 0.0f;
    m_unk_74.pointB.Y = 0.0f;
    m_unk_74.pointB.Z = 0.0f;
    m_unk_74.pointC.X = 0.0f;
    m_unk_74.pointC.Y = 0.0f;
    m_unk_74.pointC.Z = 0.0f;
    m_unk_BC.X = 0.0f;
    m_unk_BC.Y = 0.0f;
    m_unk_BC.Z = 0.0f;

    m_unk_A4.reserve(0x100);
    m_unk_B0.reserve(10);
    AddCollisionZone(0);
}
#pragma clang optimize on

void CCollisionManager::CollideWithWorld(int depth, bool isSecondPass)
{
    if (depth > 4 || (depth > 0 && !isSecondPass)) {
        m_unk_50 = m_unk_2C;
        m_unk_54 = m_unk_30;
        m_unk_58 = m_unk_34;
        return;
    }

    CollideWithTriangles();
    if (!m_unk_9C) {
        m_unk_50 = m_unk_2C + m_unk_38;
        m_unk_54 = m_unk_30 + m_unk_3C;
        m_unk_58 = m_unk_34 + m_unk_40;
        return;
    }

    const float currentX = m_unk_2C;
    const float currentY = m_unk_30;
    const float currentZ = m_unk_34;
    const float deltaX = m_unk_38;
    const float deltaY = m_unk_3C;
    const float deltaZ = m_unk_40;

    float newX;
    float newY;
    float newZ;
    float normalX;
    float normalY;
    float normalZ;

    if (m_unk_98 >= 0.05f) {
        const float distance = m_unk_98 - 0.05f;
        glitch::core::vector3df direction(m_unk_38, m_unk_3C, m_unk_40);
        direction.normalize();
        direction.X *= distance;
        direction.Y *= distance;
        direction.Z *= distance;

        newZ = m_unk_70 + direction.Z;
        newY = m_unk_6C + direction.Y;
        newX = m_unk_68 + direction.X;

        direction.normalize();
        m_unk_5C -= 0.05f * direction.X;
        m_unk_60 -= 0.05f * direction.Y;
        m_unk_64 -= 0.05f * direction.Z;

        glitch::core::vector3df normal(newX - m_unk_5C,
                                        newY - m_unk_60,
                                        newZ - m_unk_64);
        normal.normalize();
        normalX = normal.X;
        normalY = normal.Y;
        normalZ = normal.Z;
    } else {
        glitch::core::vector3df normal;
        if (s_changeSlidingPlane) {
            normal = m_unk_74.getNormal();
        } else {
            normal = glitch::core::vector3df(currentX - m_unk_5C,
                                             currentY - m_unk_60,
                                             currentZ - m_unk_64);
        }
        normal.normalize();
        normalX = normal.X;
        normalY = normal.Y;
        normalZ = normal.Z;
        newX = currentX;
        newY = currentY;
        newZ = currentZ;
    }

    float slideX = deltaX;
    float slideY = deltaY;
    float slideZ = deltaZ;
    if (isSecondPass) {
        const float candidateX = currentX + deltaX;
        const float candidateY = currentY + deltaY;
        const float candidateZ = currentZ + deltaZ;
        const float contactDot = normalX * m_unk_5C + m_unk_60 * normalY + m_unk_64 * normalZ;
        const float distance = normalX * candidateX + candidateY * normalY +
                               candidateZ * normalZ - contactDot;
        slideZ = (candidateZ - normalZ * distance) - m_unk_64;
        slideY = (candidateY - normalY * distance) - m_unk_60;
        slideX = (candidateX - normalX * distance) - m_unk_5C;
    }

    const float slideLength = __builtin_sqrtf(slideX * slideX + slideY * slideY + slideZ * slideZ);
    if (slideLength < 0.05f) {
        m_unk_50 = newX;
        m_unk_54 = newY;
        m_unk_58 = newZ;
        return;
    }

    m_unk_2C = newX;
    m_unk_30 = newY;
    m_unk_34 = newZ;
    m_unk_38 = slideX;
    m_unk_3C = slideY;
    m_unk_40 = slideZ;
    m_unk_44.X = slideX;
    m_unk_44.Y = slideY;
    m_unk_44.Z = slideZ;
    m_unk_44.normalize();

    m_unk_68 = m_unk_2C;
    m_unk_6C = m_unk_30;
    m_unk_70 = m_unk_34;
    m_unk_9C = false;
    m_unk_98 = 3.4028235e+38f;

    CollideWithWorld(depth + 1, isSecondPass);
}

void CCollisionManager::TransformCollisionTriangles(
    const glitch::core::vector3df& scale,
    const glitch::core::aabbox3df& bounds,
    bool flag)
{
    m_unk_C.resize(0);

    const int zoneCount = static_cast<int>(m_unk_18.size());
    for (int i = 0; i < zoneCount; ++i) {
        CCollisionZone* collisionZone = m_unk_18[i];
        CZone* zone = collisionZone->m_unk_C;
        if (zone == 0 || zone->m_unk_8C > 0 || zone == m_zone) {
            for (std::vector<CCollisionComponent*>::iterator it = collisionZone->m_unk_0.begin();
                 it != collisionZone->m_unk_0.end(); ++it) {
                CCollisionComponent* component = *it;
                if (!component->IsCollisionEnabled()) {
                    continue;
                }

                component->SelectColTris(bounds, m_unk_A4, flag);
                for (std::vector<int>::iterator indexIt = m_unk_A4.begin();
                     indexIt != m_unk_A4.end(); ++indexIt) {
                    ++_dbgTriangles0;
                    m_unk_C.push_back(component->m_unk_38[*indexIt]);
                    glitch::core::triangle3df& triangle = m_unk_C.back();
                    triangle.pointA.X *= scale.X;
                    triangle.pointA.Y *= scale.Y;
                    triangle.pointA.Z *= scale.Z;
                    triangle.pointB.X *= scale.X;
                    triangle.pointB.Y *= scale.Y;
                    triangle.pointB.Z *= scale.Z;
                    triangle.pointC.X *= scale.X;
                    triangle.pointC.Y *= scale.Y;
                    triangle.pointC.Z *= scale.Z;
                }
            }
        }
    }
}
