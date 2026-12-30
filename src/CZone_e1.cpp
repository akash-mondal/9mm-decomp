#include "game/CZone.h"
#include "game/CZonePortal.h"
#include "game/CZoneSceneNode.h"
#include "game/CGameObject.h"
#include "game/CSpawnPointObject.h"
#include "game/GlobalEventManager.h"
#include "glitch/IDevice.h"
#include "glitch/collada/CColladaFactory.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/scene/CBatchSceneNode.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/video/CNullDriver.h"
#include <cstdio>

extern glitch::IDevice **g_00514658;
extern glitch::collada::CColladaFactory *g_0051489c;

static_assert(__builtin_offsetof(CZone, m_unk_80) == 0x80, "CZone::m_unk_80");
static_assert(__builtin_offsetof(CZone, m_zoneSceneNode) == 0x48, "CZone::m_zoneSceneNode");
static_assert(__builtin_offsetof(CZone, m_unk_8C) == 0x8C, "CZone::m_unk_8C");
static_assert(__builtin_offsetof(CZone, m_unk_94) == 0x94, "CZone::m_unk_94");
static_assert(__builtin_offsetof(CZone, m_unk_98) == 0x98, "CZone::m_unk_98");
static_assert(__builtin_offsetof(CZone, m_unk_A4) == 0xA4, "CZone::m_unk_A4");
static_assert(__builtin_offsetof(CZone, m_unk_104) == 0x104, "CZone::m_unk_104");
static_assert(__builtin_offsetof(CGameObject, m_unk_CC) == 0xCC, "CGameObject::m_unk_CC");
static_assert(__builtin_offsetof(CSpawnPointObject, m_unk_CC) == 0xCC, "CSpawnPointObject::m_unk_CC");

void CZone::SetInvisible()
{
    if (!m_unk_94)
        return;

    m_unk_94 = false;
    --m_unk_8C;
    m_unk_A4.clear();

    for (std::vector<CZonePortal *>::iterator it = m_unk_98.begin(); it != m_unk_98.end(); ++it) {
        CZonePortal *portal = *it;
        CZone *zone = portal->m_unk_4C;
        if (zone == this)
            zone = portal->m_unk_50;
        zone->SetInvisible();
    }

    for (std::vector<CZone *>::iterator it = m_unk_104.begin(); it != m_unk_104.end(); ++it)
        (*it)->SetInvisible();
}

bool CZone::IsCollisionActive() const
{
    return true;
}

void CZone::RegisterActive()
{
    ++m_unk_8C;
}

void CZone::UnregisterActive()
{
    --m_unk_8C;
}

bool CZone::IsExterior() const
{
    return m_isExterior;
}

CNavMesh *CZone::GetNavMesh() const
{
    if (m_unk_D4)
        return m_unk_D0;
    return m_unk_CC;
}

void CZone::DetachObjectEvents()
{
    for (std::map<unsigned int, std::set<IEventRecv *> >::iterator it = m_unk_4.begin();
         it != m_unk_4.end(); ++it) {
        it->second.clear();
    }
}

void CZone::OnReceiverAttached(unsigned int eventId, bool attach)
{
    if (!attach)
        return;

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(eventId, this);
}

void CZone::OnBecomeInactive()
{
    for (std::vector<CGameObject *>::iterator it = m_unk_54.begin(); it != m_unk_54.end(); ++it)
        (*it)->OnEvent(0x12, 0);
}

void CZone::OnBecomeActive()
{
    for (std::vector<CGameObject *>::iterator it = m_unk_54.begin(); it != m_unk_54.end(); ++it)
        (*it)->OnEvent(0x11, 0);
}

CZone *CZone::CheckChangedZone(const glitch::core::vector3df &start,
                               const glitch::core::vector3df &end,
                               const CZonePortal *ignoredPortal)
{
    CZone *result = this;
    for (std::vector<CZonePortal *>::iterator it = m_unk_98.begin(); it != m_unk_98.end(); ++it) {
        CZonePortal *portal = *it;
        if (portal == ignoredPortal)
            continue;

        glitch::core::vector3df point(0.0f, 0.0f, 0.0f);
        if (portal->PassedTroughPortal(start, end, &point)) {
            float deltaX = start.X - point.X;
            float deltaY = start.Y - point.Y;
            float deltaZ = start.Z - point.Z;
            if (deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ < 3.4028235e+38f) {
                CZone *next = portal->m_unk_4C;
                if (next == this)
                    next = portal->m_unk_50;
                result = next->CheckChangedZone(point, end, portal);
            }
        }
    }
    return result;
}

void CZone::AddPortal(CZonePortal *portal)
{
    if (portal->m_unk_4C != this && portal->m_unk_50 != this) {
        printf("assert %s failed(%d) %s\n",
               "portal->GetZone1() == this || portal->GetZone2() == this", 0x1e9,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/Zone.cpp");
    }
    m_unk_98.push_back(portal);
}

void CZone::AddSpawnPoint(CSpawnPointObject *spawnPoint)
{
    CZone *volatile zone = spawnPoint->m_unk_CC;
    if (zone == this)
        return;

    m_unk_80.push_back(spawnPoint);
}

void CZone::Load()
{
    if (m_batchSceneNode) {
        printf("assert %s failed(%d) %s\n", "!m_nodeStaticBatch", 0x129,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/Zone.cpp");
    }

    if (!m_unk_4C.empty()) {
        glitch::IDevice *device = *g_00514658;
        glitch::io::IReadFile *readFile = device->m_fileSystem->createAndOpenFile(m_unk_4C.c_str());
        m_batchSceneNode = new glitch::scene::CBatchSceneNode(-1);
        m_zoneSceneNode->addChild(m_batchSceneNode);

        glitch::scene::CBatchMesh *batchMesh = m_batchSceneNode->m_batchMesh;
        if (batchMesh) {
            batchMesh->load(readFile, device->m_nullDriver, device->m_fileSystem, 0, g_0051489c);
            m_batchSceneNode->setup(false, device->m_nullDriver);
        }
        readFile->drop();
    }
}
