// Gameplay/Core/Zones/ZonesManager.cpp
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"
#include "game/CZonesManager.h"
#include "game/CZone.h"
#include "game/CZonePortal.h"
#include "game/CGameObject.h"
#include "game/CDoorComponent.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CCollisionManager.h"
#include "game/CTemplateMetaZone.h"
#include "game/C9mmSceneManager.h"
#include "game/CZoneSceneNode.h"
#include "glitch/scene/CEmptySceneNode.h"
#include "glitch/scene/SViewFrustum.h"
#include <algorithm>

extern C9mmSceneManager *g_sceneManager;

static const int META_ZONE_ID = -13;

static inline void AddZoneId(std::vector<int> &zones, int id)
{
    zones.push_back(id);
}

CZonesManager *CZonesManager::Singleton;


static inline bool IsInZone(const CZone *zone, const glitch::core::vector3df &position)
{
    return zone->m_unk_B0.isPointInside(position);
}

CZone *CZonesManager::GetZoneFromPos(const glitch::core::vector3df &position)
{
    for (std::vector<CZone *>::const_iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone) {
        if (IsInZone(*zone, position))
            return *zone;
    }
    return NULL;
}

CZonePortal *CZonesManager::FindPortal(int id)
{
    for (std::vector<CZonePortal *>::const_iterator portal = m_unk_30.begin(); portal != m_unk_30.end(); ++portal) {
        if ((*portal)->m_unk_8 == id)
            return *portal;
    }
    return NULL;
}

CZone *CZonesManager::GetZoneFromIndex(int value)
{
    return m_unk_24[value];
}

void CZonesManager::AddOcclusion(int firstPortal, int secondPortal)
{
    m_unk_48.push_back(std::pair<int, int>(firstPortal, secondPortal));
}

void CZonesManager::AddPortal(CZonePortal *zonePortal)
{
    m_unk_30.push_back(zonePortal);
}

void CZonesManager::AddZone(CZone *zone)
{
    m_unk_24.push_back(zone);
    g_sceneManager->m_name->addChild(zone->m_zoneSceneNode);
}

void CZonesManager::SetCamPath(const std::vector<glitch::core::vector3df> &path, CZone *startZone)
{
    m_unk_11 = true;
    m_unk_14 = path;
    m_unk_20 = startZone;
}

CZonesManager::~CZonesManager()
{
    for (std::vector<CZone *>::iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone)
        delete *zone;
    for (std::vector<CZonePortal *>::iterator portal = m_unk_30.begin(); portal != m_unk_30.end(); ++portal)
        delete *portal;
    if (!Singleton)
        printf("assert %s failed(%d) %s\n", "Singleton", 52, SOURCE_ROOT "../../src/Gameplay/Core/Zones/ZonesManager.cpp");
    Singleton = NULL;
}

CZonesManager::CZonesManager()
    : m_unk_0(NULL)
    , m_unk_4(0.0f, 0.0f, 0.0f)
    , m_unk_10(false)
{
    if (Singleton)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 31, SOURCE_ROOT "../../src/Gameplay/Core/Zones/ZonesManager.cpp");
    Singleton = this;
    Reset();
}

void CZonesManager::Reset()
{
    m_unk_0 = 0;
    m_unk_10 = 0;
    m_unk_20 = 0;
    m_unk_11 = 0;
}

void CZonesManager::UpdateVisibility(const glitch::scene::SViewFrustum *frustum)
{
    if (m_unk_0) {
        m_unk_0->SetInvisible();
        if (m_unk_11) {
            m_unk_11 = false;
            const CZone *zone = m_unk_20->CheckChangedZone(m_unk_14);
            if (m_unk_0 != zone)
                m_unk_0 = const_cast<CZone *>(zone);
        } else if (!m_unk_10) {
            const CZone *zone = m_unk_0->CheckChangedZone(m_unk_4, frustum->m_unk_0, NULL);
            if (m_unk_0 != zone)
                m_unk_0 = const_cast<CZone *>(zone);
        }
    } else {
        m_unk_0 = GetZoneFromPos(frustum->m_unk_0);
        if (!m_unk_0)
            printf("assert %s failed(%d) %s\n", "m_crtZone != NULL", 139, SOURCE_ROOT "../../src/Gameplay/Core/Zones/ZonesManager.cpp");
    }
    m_unk_4 = frustum->m_unk_0;
    m_unk_10 = false;
    if (m_unk_0)
        m_unk_0->SetVisible(frustum);
}

void CZonesManager::TeleportInZone(CZone *zone)
{
    for (std::vector<CZone *>::iterator it = m_unk_24.begin(); it != m_unk_24.end(); ++it)
        (*it)->SetInvisible();
    m_unk_0 = zone;
    m_unk_10 = true;
    zone->ForceVisible();
    CLevel::GetLevel()->GetPlayer()->ResetOldPosition();
}

CWayPointObject *CZonesManager::FindWayPoint(int id)
{
    for (std::vector<CZone *>::iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone) {
        CWayPointObject *wayPoint = (*zone)->GetWayPoint(id);
        if (wayPoint)
            return wayPoint;
    }
    return NULL;
}

CGameObject *CZonesManager::FindObject(int id)
{
    for (std::vector<CZone *>::iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone) {
        CGameObject *object = (*zone)->FindObject(id);
        if (object)
            return object;
    }
    return NULL;
}

void CZonesManager::UpdateNavMeshVisibility()
{
    for (std::vector<CZone *>::iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone)
        (*zone)->UpdateNavMeshVisibility();
}

CZone *CZonesManager::FindZone(int id)
{
    for (std::vector<CZone *>::const_iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone) {
        if ((*zone)->m_unk_44 == id)
            return *zone;
    }
    return NULL;
}

void CZonesManager::Draw()
{
    for (std::vector<CZone *>::iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone)
        (*zone)->Draw();
    for (unsigned int i = 0; i < m_unk_30.size(); i++)
        m_unk_30[i]->Draw();
    for (unsigned int i = 0; i < m_unk_3C.size(); i++)
        m_unk_3C[i]->Draw();
}

int CZonesManager::FindZoneIndex(int id)
{
    int index = 0;
    for (std::vector<CZone *>::const_iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone, ++index) {
        if ((*zone)->m_unk_44 == id)
            return index;
    }
    index = -1;
    return index;
}

void CZonesManager::Update(float elapsed)
{
    CLevel::s_iDebugInfoActiveZones.clear();
    CLevel::s_iDebugInfoActiveMetaZones.clear();
    CLevel::s_iDebugInfoActiveEnemies = 0;

    for (std::vector<CZone *>::iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone) {
        if ((*zone)->m_unk_8C > 0) {
            const int id = (*zone)->m_unk_44;
            if (id > 0) {
                if ((*zone)->m_unk_F8.size() == 0)
                    CLevel::s_iDebugInfoActiveZones.push_back(static_cast<int>(id));
                else
                    CLevel::s_iDebugInfoActiveMetaZones.push_back(static_cast<int>(id));
            }
        }
        (*zone)->Update(static_cast<int>(elapsed));
    }
    for (unsigned int i = 0; i < m_unk_3C.size(); i++)
        m_unk_3C[i]->Update(static_cast<int>(elapsed));
}

void CZonesManager::SaveLoad(CMemoryStream *stream)
{
    unsigned short zonesCount;
    stream->Read(zonesCount);
    if (zonesCount != m_unk_24.size())
        printf("assert %s failed(%d) %s\n", "zonesCount == m_zones.size() && \"BAD SAVE !!!\"", 534, SOURCE_ROOT "../../src/Gameplay/Core/Zones/ZonesManager.cpp");
    for (std::vector<CZone *>::iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone)
        (*zone)->SaveLoad(stream);

    unsigned short portalsCount;
    stream->Read(portalsCount);
    if (portalsCount != m_unk_30.size())
        printf("assert %s failed(%d) %s\n", "portalsCount == m_portals.size() && \"BAD SAVE !!!\"", 544, SOURCE_ROOT "../../src/Gameplay/Core/Zones/ZonesManager.cpp");
    for (std::vector<CZonePortal *>::iterator portal = m_unk_30.begin(); portal != m_unk_30.end(); ++portal)
        (*portal)->SaveLoad(stream);

    unsigned short objectsCount;
    stream->Read(objectsCount);
    for (int i = 0; i < objectsCount; i++)
        m_unk_3C[i]->SaveLoad(stream);
}

void CZonesManager::SaveSave(CMemoryStream *stream)
{
    const unsigned short zonesCount = GetInstance()->m_unk_24.size();
    stream->Write(zonesCount);
    for (std::vector<CZone *>::iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone)
        (*zone)->SaveSave(stream);

    const unsigned short portalsCount = m_unk_30.size();
    stream->Write(portalsCount);
    for (std::vector<CZonePortal *>::iterator portal = m_unk_30.begin(); portal != m_unk_30.end(); ++portal)
        (*portal)->SaveSave(stream);

    const unsigned short objectsCount = m_unk_3C.size();
    stream->Write(objectsCount);
    for (int i = 0; i != objectsCount; i++)
        m_unk_3C[i]->SaveSave(stream);
}

void CZonesManager::AddGlobalObject(CGameObject *gameObject)
{
    m_unk_3C.push_back(gameObject);
}

void CZonesManager::RemoveGlobalObject(CGameObject *gameObject)
{
    std::vector<CGameObject *>::iterator it = std::find(m_unk_3C.begin(), m_unk_3C.end(), gameObject);
    if (it != m_unk_3C.end())
        m_unk_3C.erase(it);
}

CZone *CZonesManager::FindOrCreateMetaZone(int firstZone, int secondZone)
{
    CZone *metaZone;
    for (std::vector<CZone *>::iterator zone = m_unk_24.begin(); zone != m_unk_24.end(); ++zone) {
        metaZone = *zone;
        if (metaZone->m_unk_44 == META_ZONE_ID && metaZone->m_unk_F8.size() == 2) {
            if ((metaZone->m_unk_F8[0] == firstZone && metaZone->m_unk_F8[1] == secondZone)
                || (metaZone->m_unk_F8[1] == firstZone && metaZone->m_unk_F8[0] == secondZone))
                return metaZone;
        }
    }

    CTemplateMetaZone metaZoneTemplate;
    CContainerZone first;
    CContainerZone second;
    first.m_unk_0 = firstZone;
    second.m_unk_0 = secondZone;
    metaZoneTemplate.CComponentBase::m_unk_4 = META_ZONE_ID;
    metaZoneTemplate.CComponentMetaZone::m_unk_4.push_back(first);
    metaZoneTemplate.CComponentMetaZone::m_unk_4.push_back(second);

    metaZone = new CZone();
    metaZone->CreateMetaZone(&metaZoneTemplate);
    metaZone->m_unk_C8 = CLevel::GetLevel()->m_collisionManager->AddCollisionZone(metaZone);
    AddZone(metaZone);
    metaZone->Init1();
    metaZone->Init2();
    return metaZone;
}

static inline void AddOccludedPortal(CZonePortal *portal, const CZonePortal *occluded)
{
    portal->m_unk_6C.insert(occluded);
}

void CZonesManager::Init()
{
    for (std::vector<CZonePortal *>::const_iterator it = m_unk_30.begin(); it != m_unk_30.end(); ++it) {
        (*it)->Init();
    }

    for (std::vector<std::pair<int, int> >::const_iterator it = m_unk_48.begin(); it != m_unk_48.end(); ++it) {
        CZonePortal *portal1 = FindPortal(it->first);
        CZonePortal *portal2 = FindPortal(it->second);
        if (portal1 && portal2) {
            AddOccludedPortal(portal1, portal2);
            AddOccludedPortal(portal2, portal1);
        }
    }

    CZonesManager *manager = GetInstance();
    for (std::vector<CZone *>::const_iterator it = manager->m_unk_24.begin(); it != manager->m_unk_24.end(); ++it) {
        (*it)->Init1();
    }
    for (std::vector<CZone *>::const_iterator it = manager->m_unk_24.begin(); it != manager->m_unk_24.end(); ++it) {
        (*it)->InitZones();
    }
    for (std::vector<CZone *>::const_iterator it = manager->m_unk_24.begin(); it != manager->m_unk_24.end(); ++it) {
        (*it)->Init2();
    }
    for (std::vector<CZone *>::const_iterator it = manager->m_unk_24.begin(); it != manager->m_unk_24.end(); ++it) {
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
        CDoorComponent *door = static_cast<CDoorComponent *>(doors[i]->GetComponent(0x2b));
        CZonePortal *portal = FindPortal(door->m_unk_18);
        CZone *metaZone = FindOrCreateMetaZone(portal->m_unk_4C->m_unk_44, portal->m_unk_50->m_unk_44);
        doors[i]->SetZone(metaZone);
        metaZone->UpdateAddRemoveLists();
        RemoveGlobalObject(doors[i]);
    }
}
