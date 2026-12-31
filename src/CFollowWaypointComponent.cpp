#include "game/CComponentFollowWaypoint.h"
#include "game/CMemoryStream.h"
#include "game/CFollowWaypointComponent.h"
#include "game/CLevel.h"
#include "game/CWayPointObject.h"
#include "game/CGameObject.h"
#include "game/CZonesManager.h"


void CComponentFollowWaypoint::Load(CMemoryStream* stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
}

DEFINED_IN_HEADER(CComponentFollowWaypoint::~CComponentFollowWaypoint() {})

int CFollowWaypointComponent::GetType() const
{
    return 0x33;
}

void CFollowWaypointComponent::SetNextPoint(CWayPointObject *wayPoint)
{
    if (!wayPoint) {
        m_gameObject->SetPosition(m_unk_14->m_unk_C);
        wayPoint = m_unk_14;
    }

    m_unk_18 = wayPoint;
    m_unk_1C = wayPoint->m_unk_C - m_gameObject->m_unk_58;
    m_unk_28 = m_unk_1C.getLength();
    if (m_unk_28 > 0.0f)
        m_unk_1C *= 1.0f / m_unk_28;
}

void CFollowWaypointComponent::Update(int elapsedMs)
{
    const float distance = m_componentFollowWaypoint->m_unk_4 * elapsedMs * 0.001f;
    glitch::core::vector3df position = m_gameObject->m_unk_58;
    position += m_unk_1C * distance;
    m_gameObject->SetPosition(position);
    m_unk_28 -= distance;
    if (m_unk_28 < 0.0f)
        SetNextPoint(m_unk_18->m_wayPointObject);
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

CFollowWaypointComponent::~CFollowWaypointComponent()
{
    if (m_componentFollowWaypoint && m_componentFollowWaypoint != m_unk_8)
        delete m_componentFollowWaypoint;
}

void CFollowWaypointComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentFollowWaypoint = new CComponentFollowWaypoint();
        m_componentFollowWaypoint->Load(stream);
    } else {
        m_componentFollowWaypoint = static_cast<CComponentFollowWaypoint *>(m_unk_8);
    }
}

CFollowWaypointComponent::CFollowWaypointComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_unk_14(NULL), m_unk_18(NULL)
{
}
