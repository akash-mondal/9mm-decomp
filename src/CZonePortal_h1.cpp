#include "game/CZonePortal.h"
#include "game/CTemplatePortal.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/scene/SViewFrustum.h"
#include "game/CZonesManager.h"
#include "game/CZone.h"

bool CZonePortal::IntersectsFrustum(glitch::scene::SViewFrustum &frustum) const
{
    if (!m_unk_C)
        return false;

    using glitch::core::vector3df;
    using glitch::core::plane3df;
    const vector3df corners[] = {m_unk_10, m_unk_1C, m_unk_28, m_unk_34};
    plane3df *planes[] = {&frustum.m_unk_C, 0, &frustum.m_unk_2C,
                         &frustum.m_unk_3C, &frustum.m_unk_4C, &frustum.m_unk_5C};
    int clippedPlanes[4];
    int clippedCount = 0;
    for (int planeIndex = 5; planeIndex >= 0; --planeIndex) {
        if (planeIndex == 1)
            continue;
        const plane3df &plane = *planes[planeIndex];
        int behind = 0;
        for (int corner = 0; corner < 4; ++corner) {
            float distance = corners[corner].X * plane.Normal.X +
                             corners[corner].Y * plane.Normal.Y +
                             corners[corner].Z * plane.Normal.Z + plane.D;
            if (distance < -0.000001f)
                ++behind;
        }
        if (behind == 0)
            return false;
        if (planeIndex >= 2 && behind == 4)
            clippedPlanes[clippedCount++] = planeIndex;
    }
    if (clippedCount == 0)
        return true;

    plane3df portalPlanes[4];
    bool used[4] = {false, false, false, false};
    const vector3df *vertices[] = {&m_unk_10, &m_unk_1C, &m_unk_28, &m_unk_34};
    for (int edge = 0; edge < 4; ++edge) {
        const vector3df &first = *vertices[edge];
        const vector3df &second = *vertices[(edge + 1) % 4];
        vector3df nextDirection = {second.X - frustum.m_unk_0,
                                  second.Y - frustum.m_unk_4,
                                  second.Z - frustum.m_unk_8};
        vector3df direction = {first.X - frustum.m_unk_0,
                              first.Y - frustum.m_unk_4,
                              first.Z - frustum.m_unk_8};
        vector3df normal = {
            nextDirection.Y * direction.Z - direction.Y * nextDirection.Z,
            nextDirection.Z * direction.X - direction.Z * nextDirection.X,
            nextDirection.X * direction.Y - direction.X * nextDirection.Y
        };
        portalPlanes[edge].Normal = *normal.normalize();
        plane3df &plane = portalPlanes[edge];
        plane.D = -(frustum.m_unk_0 * plane.Normal.X + frustum.m_unk_4 * plane.Normal.Y +
                    plane.Normal.Z * frustum.m_unk_8);
        float distance = plane.D + (plane.Normal.X * m_unk_40 + plane.Normal.Y * m_unk_44 +
                                    plane.Normal.Z * m_unk_48);
        if (distance > 0.000001f) {
            plane.Normal.X = -plane.Normal.X;
            plane.Normal.Y = -plane.Normal.Y;
            plane.Normal.Z = -plane.Normal.Z;
            plane.D = -(frustum.m_unk_0 * plane.Normal.X + frustum.m_unk_4 * plane.Normal.Y +
                        plane.Normal.Z * frustum.m_unk_8);
        }
    }
    for (int index = 0; index < clippedCount; ++index) {
        plane3df &plane = *planes[clippedPlanes[index]];
        int best = -1;
        float bestDot = -1.0f;
        for (int edge = 0; edge < 4; ++edge) {
            if (used[edge])
                continue;
            const vector3df &normal = portalPlanes[edge].Normal;
            float dot = plane.Normal.X * normal.X + plane.Normal.Y * normal.Y + plane.Normal.Z * normal.Z;
            if (dot > bestDot) {
                bestDot = dot;
                best = edge;
            }
        }
        if (best >= 0) {
            plane = portalPlanes[best];
            used[best] = true;
        }
    }

    frustum.m_unk_78 = frustum.m_unk_0;
    frustum.m_unk_7C = frustum.m_unk_4;
    frustum.m_unk_80 = frustum.m_unk_8;
    frustum.m_unk_6C = frustum.m_unk_0;
    frustum.m_unk_70 = frustum.m_unk_4;
    frustum.m_unk_74 = frustum.m_unk_8;
    vector3df intersection = {0.0f, 0.0f, 0.0f};
    const int sidePlanes[] = {5, 5, 4, 4};
    const int verticalPlanes[] = {2, 3, 2, 3};
    for (int corner = 0; corner < 4; ++corner) {
        if (frustum.m_unk_C.getIntersectionWithPlanes(*planes[sidePlanes[corner]],
                                                    *planes[verticalPlanes[corner]], intersection)) {
            if (intersection.X > frustum.m_unk_78) frustum.m_unk_78 = intersection.X;
            if (intersection.Y > frustum.m_unk_7C) frustum.m_unk_7C = intersection.Y;
            if (intersection.Z > frustum.m_unk_80) frustum.m_unk_80 = intersection.Z;
            if (intersection.X < frustum.m_unk_6C) frustum.m_unk_6C = intersection.X;
            if (intersection.Y < frustum.m_unk_70) frustum.m_unk_70 = intersection.Y;
            if (intersection.Z < frustum.m_unk_74) frustum.m_unk_74 = intersection.Z;
        }
    }
    return true;
}

void CZonePortal::Init()
{
    using glitch::core::CMatrix4;
    using glitch::core::plane3df;
    using glitch::core::vector3df;

    CTemplatePortal *portal = m_templatePortal;
    m_unk_8 = portal->CComponentBase::m_unk_4;

    CMatrix4<float> transform(CMatrix4<float>::E_CONSTRUCTOR_2);
    const float degreesToRadians = 0.01745329f;
    const vector3df rotation(portal->m_unk_14.X * degreesToRadians,
                             portal->m_unk_14.Y * degreesToRadians,
                             portal->m_unk_14.Z * degreesToRadians);
    transform.setRotationRadians(rotation);
    transform.postScale(portal->m_unk_20);

    const float halfWidth = portal->CComponentBuiltinPlane::m_unk_4.X * 0.5f;
    const float halfHeight = portal->CComponentBuiltinPlane::m_unk_4.Y * 0.5f;
    const float negativeHalfWidth = portal->CComponentBuiltinPlane::m_unk_4.X * -0.5f;
    const float negativeHalfHeight = portal->CComponentBuiltinPlane::m_unk_4.Y * -0.5f;
    m_unk_10 = vector3df(halfWidth, halfHeight, 0.0f);
    m_unk_1C = vector3df(negativeHalfWidth, halfHeight, 0.0f);
    m_unk_28 = vector3df(negativeHalfWidth, negativeHalfHeight, 0.0f);
    m_unk_34 = vector3df(halfWidth, negativeHalfHeight, 0.0f);

    transform.definitelyIdentityMatrix = false;
    transform.M[12] = portal->CComponentBase::m_unk_8.X;
    transform.M[13] = portal->CComponentBase::m_unk_8.Y;
    transform.M[14] = portal->CComponentBase::m_unk_8.Z;

    vector3df *corners[4] = {&m_unk_10, &m_unk_1C, &m_unk_28, &m_unk_34};
    for (int corner = 0; corner < 4; ++corner) {
        const vector3df &local = *corners[corner];
        vector3df world;
        world.X = local.X * transform.M[0] + local.Y * transform.M[4] + local.Z * transform.M[8] + transform.M[12];
        world.Y = local.X * transform.M[1] + local.Y * transform.M[5] + local.Z * transform.M[9] + transform.M[13];
        world.Z = local.X * transform.M[2] + local.Y * transform.M[6] + local.Z * transform.M[10] + transform.M[14];
        *corners[corner] = world;
    }

    m_unk_40 = (m_unk_10.X + m_unk_1C.X + m_unk_28.X + m_unk_34.X) * 0.25f;
    m_unk_44 = (m_unk_10.Y + m_unk_1C.Y + m_unk_28.Y + m_unk_34.Y) * 0.25f;
    m_unk_48 = (m_unk_10.Z + m_unk_1C.Z + m_unk_28.Z + m_unk_34.Z) * 0.25f;

    plane3df plane;
    plane.setPlane(m_unk_10, m_unk_1C, m_unk_28);
    m_unk_5C = plane;

    m_unk_50 = 0;
    m_unk_4C = 0;
    m_unk_54 = portal->CComponentZonesLink::m_unk_4;
    m_unk_58 = portal->CComponentZonesLink::m_unk_8;
    m_unk_C = portal->m_unk_2C;
    m_unk_D = portal->CComponentZonesLink::m_unk_C;

    if (!CZonesManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/ZonesManager.h");
    m_unk_4C = CZonesManager::Singleton->FindZone(m_unk_54);

    if (!CZonesManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/ZonesManager.h");
    m_unk_50 = CZonesManager::Singleton->FindZone(m_unk_58);

    if (!m_unk_4C || !m_unk_50)
        printf("assert %s failed(%d) %s\n", "m_zone1 && m_zone2", 0x65,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/ZonePortal.cpp");
    m_unk_4C->AddPortal(this);
    m_unk_50->AddPortal(this);

    m_unk_6C.clear();
}
