#include "game/CZonesManager.h"
#include "game/CZone.h"
#include "game/CZonePortal.h"
#include "game/CGameObject.h"
#include "game/CDoorComponent.h"
#include <cstdio>
#include "functions.h"
#include "globals.h"



void CZonesManager::Init()
{
    for (std::vector<CZonePortal *>::iterator it = m_unk_30.begin(); it != m_unk_30.end(); ++it) {
        (*it)->Init();
    }

    for (std::vector<std::pair<int, int> >::iterator it = m_unk_48.begin(); it != m_unk_48.end(); ++it) {
        CZonePortal *portal1 = FindPortal(it->first);
        CZonePortal *portal2 = FindPortal(it->second);
        if (portal1 && portal2) {
            portal1->m_unk_6C.insert(portal2);
            portal2->m_unk_6C.insert(portal1);
        }
    }

    if (!Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/ZonesManager.h");
    }

    for (std::vector<CZone *>::iterator it = Singleton->m_unk_24.begin(); it != Singleton->m_unk_24.end(); ++it) {
        (*it)->Init1();
    }
    for (std::vector<CZone *>::iterator it = Singleton->m_unk_24.begin(); it != Singleton->m_unk_24.end(); ++it) {
        (*it)->InitZones();
    }
    for (std::vector<CZone *>::iterator it = Singleton->m_unk_24.begin(); it != Singleton->m_unk_24.end(); ++it) {
        (*it)->Init2();
    }
    for (std::vector<CZone *>::iterator it = Singleton->m_unk_24.begin(); it != Singleton->m_unk_24.end(); ++it) {
        (*it)->UpdateAddRemoveLists();
    }

    for (unsigned int i = 0; i < m_unk_3C.size(); ++i) {
        m_unk_3C[i]->Init(NULL);
    }

    std::vector<CGameObject *> doors;
    for (unsigned int i = 0; i < m_unk_3C.size(); ++i) {
        if (m_unk_3C[i]->m_unk_7C == 0x4e21) {
            doors.push_back(m_unk_3C[i]);
        }
    }

    for (unsigned int i = 0; i < doors.size(); ++i) {
        CGameObject *object = doors[i];
        CDoorComponent *door = static_cast<CDoorComponent *>(object->GetComponent(0x2b));
        CZonePortal *portal = FindPortal(door->m_unk_18);
        CZone *metaZone = FindOrCreateMetaZone(portal->m_unk_4C->m_unk_44, portal->m_unk_50->m_unk_44);
        object->SetZone(metaZone);
        metaZone->UpdateAddRemoveLists();
        RemoveGlobalObject(object);
    }
}

void CZonesManager::AddGlobalObject(CGameObject *gameObject)
{
    m_unk_3C.push_back(gameObject);
}

void CZonesManager::AddZone(CZone *zone)
{
    m_unk_24.push_back(zone);
    g_sceneManager->m_name->addChild(zone->m_zoneSceneNode);
}

void CZonesManager::AddPortal(CZonePortal *zonePortal)
{
    m_unk_30.push_back(zonePortal);
}

CZone *CZonesManager::GetZoneFromIndex(int value)
{
    return m_unk_24[value];
}

void CZonesManager::Reset()
{
    m_unk_0 = 0;
    m_unk_10 = 0;
    m_unk_20 = 0;
    m_unk_11 = 0;
}
