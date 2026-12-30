#include "game/CWayPointObject.h"
#include "game/CComponentWaypoint.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"

void CWayPointObject::Create(CMemoryStream *memoryStream)
{
    reinterpret_cast<CComponentWaypoint *>(this)->Load(memoryStream);
}

CWayPointObject::~CWayPointObject()
{
}

CWayPointObject::CWayPointObject(CZone *zone)
    : m_wayPointObject(NULL), m_zone(zone), m_unk_34(true)
{
}

void CWayPointObject::Init(CZone *zone)
{
    if (zone == NULL)
        printf("assert %s failed(%d) %s\n", "pZone && \" WayPoint OutSide of zone !!!\"", 47,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Objects/WaypointObject.cpp");

    m_wayPointObject = zone->GetWayPoint(m_unk_18);
    if (m_wayPointObject == NULL && m_unk_18 >= 0) {
        CZonesManager *manager = CZonesManager::GetInstance();
        for (std::vector<CZone *>::iterator it = manager->m_unk_24.begin(); it != manager->m_unk_24.end(); ++it) {
            m_wayPointObject = (*it)->GetWayPoint(m_unk_18);
            if (m_wayPointObject != NULL)
                break;
        }
    }

    m_unk_34 = m_unk_8;
    m_unk_38 = 0;
}

void CWayPointObject::Update(int value)
{
}
