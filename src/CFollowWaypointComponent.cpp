#include "game/CFollowWaypointComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CLevel.h"
#include "game/CWayPointObject.h"

int CFollowWaypointComponent::GetType() const
{
    return 0x33;
}

void CFollowWaypointComponent::Init()
{
    int number = m_componentFollowWaypoint->m_unk_8;
    if (number >= 0) {
        CLevel *level = CLevel::GetLevel();
        CWayPointObject *wayPointObject = level->GetZonesManager()->FindWayPoint(number);
        m_unk_14 = wayPointObject;
        if (!wayPointObject) {
            printf("assert %s failed(%d) %s\n", "m_startWaypoint", 0x3e, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/FollowWaypointComponent.cpp");
        }
        m_gameObject->SetPosition(m_unk_14->m_unk_C);
        SetNextPoint(m_unk_14);
    }
}
