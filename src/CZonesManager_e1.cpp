#include "game/CZonesManager.h"
#include "game/CZone.h"
#include "functions.h"
#include "globals.h"
#include "game/CZonePortal.h"

CZone *CZonesManager::GetZoneFromIndex(int value)
{
    return m_unk_24[value];
}

void CZonesManager::AddPortal(CZonePortal *zonePortal)
{
    m_unk_30.push_back(zonePortal);
}

void CZonesManager::Reset()
{
    m_unk_0 = 0;
    m_unk_10 = 0;
    m_unk_20 = 0;
    m_unk_11 = 0;
}

void CZonesManager::AddZone(CZone *zone)
{
    m_unk_24.push_back(zone);
    g_sceneManager->m_name->addChild(zone->m_zoneSceneNode);
}
