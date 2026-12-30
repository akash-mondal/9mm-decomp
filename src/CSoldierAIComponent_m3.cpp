#include "game/CSoldierAIComponent.h"
#include "game/CAwarenessComponent.h"
#include "game/CCoverPoint.h"
#include "game/CComponentSoldierAI.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CMotionComponent.h"
#include "game/CWayPointObject.h"
#include "game/CZonesManager.h"
#include "game/PlayerComponent.h"
#include "glitch/core/vector3d.h"

void CSoldierAIComponent::StarRunningToWaypoint(int waypointId)
{
    if (waypointId > 0) {
        CWayPointObject* waypoint = CLevel::GetLevel()->GetZonesManager()->FindWayPoint(waypointId);
        if (waypoint) {
            m_wayPointObject = waypoint;
            CMotionComponent* motion = m_gameObject->m_motionComponent;
            motion->m_unk_138 = false;
            motion->m_unk_13C.X = 0.0f;
            motion->m_unk_13C.Y = 0.0f;
            motion->m_unk_13C.Z = 0.0f;
            motion->StartRunToPositionUsingNavMesh(waypoint->m_unk_C, waypoint->m_zone);
            motion->LookAtYaw(waypoint->m_unk_C, 360.0f);
            m_componentSoldierAI->m_unk_28 = true;
        }
    } else {
        CWayPointObject* waypoint = CLevel::GetLevel()->GetPlayerComponent()->m_wayPointObject;
        if (waypoint) {
            m_wayPointObject = waypoint;
            const glitch::core::vector3df waypointPosition = waypoint->m_unk_C;
            glitch::core::vector3df direction(
                waypointPosition.X - m_gameObject->m_unk_58.X,
                waypointPosition.Y - m_gameObject->m_unk_58.Y,
                waypointPosition.Z - m_gameObject->m_unk_58.Z);
            direction.normalize();

            CMotionComponent* motion = m_gameObject->m_motionComponent;
            motion->m_unk_138 = false;
            motion->m_unk_13C.X = 0.0f;
            motion->m_unk_13C.Y = 0.0f;
            motion->m_unk_13C.Z = 0.0f;

            const float meleeRange = m_gameObject->m_awarenessComponent->GetMeleeRange();
            const glitch::core::vector3df target(
                waypointPosition.X - meleeRange * direction.X,
                waypointPosition.Y - meleeRange * direction.Y,
                waypointPosition.Z - meleeRange * direction.Z);
            motion->StartRunToPositionUsingNavMesh(target, waypoint->m_zone);
            motion->LookAtYaw(waypoint->m_unk_C, 360.0f);
            m_componentSoldierAI->m_unk_28 = true;
        }
    }

    if (m_wayPointObject) {
        m_unk_6F = false;
        if (m_coverPoint) {
            m_coverPoint->m_unk_0 = 0;
            m_coverPoint = nullptr;
        }
        m_unk_74 = 0;
        if (m_unk_78) {
            m_gameObject->m_motionComponent->StopMotion(false);
        }
        m_unk_78 = false;
    }
}
