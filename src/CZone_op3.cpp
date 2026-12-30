#include "game/CZone.h"
#include "game/CSpawnPointObject.h"
#include "game/CZonePortal.h"
#include <cstdio>

void CZone::AddSpawnPoint(CSpawnPointObject *spawnPoint)
{
    if (spawnPoint->m_unk_CC != this)
        m_unk_80.push_back(spawnPoint);
}

void CZone::AddPortal(CZonePortal *portal)
{
    if (portal->m_unk_4C != this && this != portal->m_unk_50)
        printf("assert %s failed(%d) %s\n", "portal->GetZone1() == this || portal->GetZone2() == this", 0x1e9,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/Zone.cpp");
    m_unk_98.push_back(portal);
}
