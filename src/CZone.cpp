// Gameplay/Core/Zones/Zone.cpp
#define ZONES_MANAGER_FILE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/ZonesManager.h"

#include "glitch/ps/PSConstants.h"
#include "functions.h"
#include "game/CZone.h"
#include "game/CCollisionManager.h"
#include "game/CContainerZone.h"
#include "game/CCoverPoint.h"
#include "game/CCustomColladaFactory.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CNavMesh.h"
#include "game/CSpawnPointObject.h"
#include "game/CTemplateMetaZone.h"
#include "game/CTemplatePortal.h"
#include "game/CTemplateZone.h"
#include "game/CWayPointObject.h"
#include "game/CZonePortal.h"
#include "game/CZoneSceneNode.h"
#include "game/CZonesManager.h"
#include "game/EvGenericParam.h"
#include "game/GlobalEventManager.h"
#include "game/MpManager.h"
#include "game/TCoverObject.h"
#include "game/TWayPoint.h"
#include "glitch/IDevice.h"
#include "glitch/core/line3d.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/scene/CBatchSceneNode.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/video/SColor.h"
#include <algorithm>
#include <cfloat>
#include <cstdio>
#define ZONE_FILE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/Zone.cpp"
typedef std::vector<std::pair<const CZone *, std::pair<const CZonePortal *, const CZonePortal *> > > PortalStack;

enum { EVENT_OBJECT_DELETED = 0x25, EVENT_WAY_POINT_DELETED = 0x26 };

extern glitch::IDevice *g_device;
extern CCustomColladaFactory g_customColladaFactory;
void DebugRenderLine(const glitch::core::line3df &, const glitch::video::SColor &, bool);

static inline void SetPosition(CMemoryStream *stream, int position)
{
    if (position > stream->m_unk_8)
        printf("assert %s failed(%d) %s\n", "pos <= m_length", 0x19, "../../src/IO/Memory/MemoryStream.h");
    stream->m_unk_C = position;
}

bool CZonePortal::NotOccluded(const CZonePortal *portal)
{
    return m_unk_6C.find(portal) == m_unk_6C.end();
}

int EvGenericParam::GetSize() const
{
    return 8;
}

CZone::CZone()
    : m_unk_44(0)
    , m_batchSceneNode(NULL)
    , m_unk_54(0)
    , m_unk_8C(0)
    , m_unk_94(false)
    , m_unk_C8(-1)
    , m_unk_CC(NULL)
    , m_unk_D0(NULL)
    , m_unk_D4(false)
    , m_unk_110("")
    , m_unk_114(0)
    , m_isExterior(true)
{
    m_zoneSceneNode = new CZoneSceneNode(-1, &m_unk_A4);
    m_zoneSceneNode->setVisible(false);
}

CZone::~CZone()
{
    UpdateAddRemoveLists();
    Unload(true);
    if (m_zoneSceneNode) {
        m_zoneSceneNode->remove();
        m_zoneSceneNode->drop();
    }
}

void CZone::Create(CMemoryStream *stream)
{
    CTemplateZone zoneTemplate;
    zoneTemplate.Load(stream);
    m_unk_44 = zoneTemplate.m_unk_4;
    m_unk_110.assign(zoneTemplate.m_unk_34.c_str());
    m_unk_114 = *reinterpret_cast<int *>(&zoneTemplate.m_unk_38);
    m_isExterior = zoneTemplate.m_unk_3C;
    m_zoneSceneNode->updateAbsolutePosition(false);
    m_zoneSceneNode->setID(m_unk_44);
    m_unk_4C = zoneTemplate.m_unk_30;
    if (CLevel::GetLevel()->ShouldLoadZone(m_unk_44))
        Load();
}

void CZone::CreateMetaZone(CMemoryStream *stream)
{
    CTemplateMetaZone metaZone;
    metaZone.Load(stream);
    CreateMetaZone(&metaZone);
}

void CZone::Init1()
{
    for (std::list<TWayPoint>::iterator it = m_unk_F0.begin(); it != m_unk_F0.end(); ++it) {
        it->m_unk_0->Init(this);
        it->m_unk_4 = false;
    }
    UpdateAddRemoveLists();
}

void CZone::Init2()
{
    for (std::vector<int>::iterator id = m_unk_F8.begin(); id != m_unk_F8.end(); ++id) {
        CZone *zone = CZonesManager::GetInstance()->FindZone(*id);
        if (zone)
            zone->m_unk_104.push_back(this);
    }
    m_unk_78.clear();
    UpdateAddRemoveLists();

    for (std::vector<CSpawnPointObject *>::iterator spawnPoint = m_unk_80.begin(); spawnPoint != m_unk_80.end(); ++spawnPoint)
        (*spawnPoint)->Init(this);

    m_unk_B0.MaxEdge.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    m_unk_B0.MinEdge.set(FLT_MAX, FLT_MAX, FLT_MAX);
    for (std::vector<CGameObject *>::iterator object = m_unk_54.begin(); object != m_unk_54.end(); ++object) {
        (*object)->Init(this);
        glitch::scene::ISceneNode *node = (*object)->GetSceneNode();
        if (node) {
            node->updateAbsolutePosition(true);
            m_unk_B0.addInternalBox(node->getTransformedBoundingBox());
        }
    }
    if (m_batchSceneNode)
        m_unk_B0.addInternalBox(m_batchSceneNode->getTransformedBoundingBox());
    UpdateAddRemoveLists();
}

void CZone::InitZones()
{
    for (std::vector<CGameObject *>::iterator it = m_unk_54.begin(); it != m_unk_54.end(); ++it) {
        CGameObject *object = *it;
        if (object->m_unk_7C != 0x4e21)
            object->SetZone(object->m_unk_D0);
    }
    UpdateAddRemoveLists();
}

void CZone::Reset()
{
    m_unk_8C = 0;
    m_unk_90 = 0;
    m_unk_94 = false;
    m_unk_D4 = false;

    m_zoneSceneNode->setVisible(false);
    for (std::vector<CGameObject *>::iterator it = m_unk_54.begin(); it != m_unk_54.end(); ++it)
        (*it)->ResetObject();

    for (std::list<TWayPoint>::iterator it = m_unk_D8.begin(); it != m_unk_D8.end(); ++it)
        it->m_unk_4 = false;

    UpdateAddRemoveLists();
    m_unk_98.clear();
}

void CZone::Update(int milliseconds)
{
    CLevel::GetLevel()->m_collisionManager->ForceCheckZone(this);
    if (m_unk_8C == 0 && m_unk_90 != 0)
        OnBecomeInactive();
    if (m_unk_8C != 0 && m_unk_90 == 0)
        OnBecomeActive();
    m_unk_90 = m_unk_8C;

    UpdateAddRemoveLists();
    UpdateEvents(milliseconds);
    for (int i = static_cast<int>(m_unk_54.size()) - 1; i >= 0; --i) {
        CGameObject *object = m_unk_54[i];
        if (MpManager::GetInstance()->IsMultiplayerGame()) {
            object->Update(milliseconds);
            if (object->GetSceneNode())
                object->GetSceneNode()->updateAbsolutePosition(true);
        } else if (m_unk_8C != 0 || object->ForceUpdate()) {
            object->Update(milliseconds);
        }
    }
    CLevel::GetLevel()->m_collisionManager->ForceCheckZone(NULL);
}

void CZone::UpdateAddRemoveLists()
{
    for (std::vector<CGameObject *>::iterator it = m_unk_60.begin(); it != m_unk_60.end(); ++it) {
        std::vector<CGameObject *>::iterator removed = std::find(m_unk_6C.begin(), m_unk_6C.end(), *it);
        if (m_unk_6C.end() != removed) {
            m_unk_6C.erase(removed);
        } else {
            if (!(std::find(m_unk_54.begin(), m_unk_54.end(), *it) == m_unk_54.end()))
                printf("assert %s failed(%d) %s\n", "std::find(m_gameObjects.begin(), m_gameObjects.end(), *it) == m_gameObjects.end()", 0x22c, ZONE_FILE);
            m_unk_54.push_back(*it);
        }
    }
    m_unk_60.clear();

    for (std::vector<CGameObject *>::iterator it = m_unk_6C.begin(); it != m_unk_6C.end(); ++it) {
        std::vector<CGameObject *>::iterator object = std::find(m_unk_54.begin(), m_unk_54.end(), *it);
        if (object != m_unk_54.end())
            m_unk_54.erase(object);
    }
    m_unk_6C.clear();
}

void CZone::AddWayPoint(CWayPointObject *wayPoint)
{
    if (!wayPoint) {
        printf("assert %s failed(%d) %s\n",
               "obj && \" trying to add a NULL WAYPOINT !!!!\"",
               0x374,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/Zone.cpp");
    }

    TWayPoint entry;
    entry.m_unk_0 = wayPoint;
    entry.m_unk_4 = false;
    entry.m_unk_8 = 3.4028235e+38f;
    m_unk_F0.push_back(entry);
    if (wayPoint->m_unk_1C)
        m_unk_D8.push_back(entry);
    if (wayPoint->m_unk_1F)
        m_unk_E8.push_back(entry);
    if (wayPoint->m_unk_1E)
        m_unk_E0.push_back(entry);
}

void CZone::OnReceiverDetached(unsigned int eventId, bool detach)
{
    if (!detach)
        return;

    GlobalEventManager::GetInstance()->detach(eventId, this);
}

void CZone::Unload(bool isDetaching)
{
    for (std::vector<CGameObject *>::iterator object = m_unk_54.begin(); object != m_unk_54.end(); ++object) {
        const EvGenericParam event(EVENT_OBJECT_DELETED, *object);
        GlobalEventManager::GetInstance()->raiseAsync(event);
        if (!(*object)->m_pool)
            delete *object;
    }
    m_unk_54.clear();
    m_unk_78.clear();
    m_unk_80.clear();

    for (std::list<TWayPoint>::iterator wayPoint = m_unk_F0.begin(); wayPoint != m_unk_F0.end(); ++wayPoint) {
        const EvGenericParam event(EVENT_WAY_POINT_DELETED, wayPoint->m_unk_0);
        GlobalEventManager::GetInstance()->raiseAsync(event);
        delete wayPoint->m_unk_0;
    }
    m_unk_F0.clear();
    m_unk_D8.clear();
    m_unk_E0.clear();
    m_unk_E8.clear();

    if (m_unk_CC) {
        delete m_unk_CC;
        m_unk_CC = NULL;
    }
    if (m_unk_D0) {
        delete m_unk_D0;
        m_unk_D0 = NULL;
    }
    if (m_batchSceneNode) {
        m_batchSceneNode->remove();
        m_batchSceneNode->drop();
        m_batchSceneNode = NULL;
    }
    if (isDetaching)
        DetachAllEventsFromGlobalEventManager();
    else
        DetachObjectEvents();
}

void CZone::DetachAllEventsFromGlobalEventManager()
{
    for (std::map<unsigned int, std::set<IEventRecv *> >::iterator it = m_unk_4.begin();
         it != m_unk_4.end(); ++it) {
        GlobalEventManager::GetInstance()->detach(it->first, this);
    }
}

void CZone::SetVisible(const glitch::scene::SViewFrustum *frustum)
{
    PortalStack portalStack;
    portalStack.reserve(32);
    SetVisible(frustum, NULL, portalStack);
}

void CZone::SetVisible(const glitch::scene::SViewFrustum *frustum, const CZonePortal *from, PortalStack &portalStack)
{
    glitch::scene::SViewFrustum visibleFrustum(*frustum);
    if (from) {
        if (CZonesManager::GetInstance()->m_unk_0 == this)
            return;
        if (!from->IntersectsFrustum(visibleFrustum))
            return;
    }

    for (std::vector<CZone *>::iterator zone = m_unk_104.begin(); zone != m_unk_104.end(); ++zone)
        (*zone)->SetVisible(frustum);
    m_unk_A4.push_back(visibleFrustum);

    for (std::vector<CZonePortal *>::iterator it = m_unk_98.begin(); it != m_unk_98.end(); ++it) {
        CZonePortal *portal = *it;
        if (from == portal)
            continue;
        if (std::find(portalStack.begin(), portalStack.end(), PortalStack::value_type(this, std::make_pair(static_cast<const CZonePortal *>(portal), from))) != portalStack.end())
            continue;

        const unsigned long long cell = CLevel::GetLevel()->PackLOMAP(portal->m_unk_8, 0);
        if ((!CLevel::GetLevel()->isCurrentCellValid() || CLevel::GetLevel()->isSceneNodePresent(cell))
            && (!from || portal->NotOccluded(from)) && portal->IntersectsWithFrustum(visibleFrustum)) {
            portalStack.push_back(PortalStack::value_type(this, std::make_pair(static_cast<const CZonePortal *>(portal), from)));
            portal->GetOtherZone(this)->SetVisible(&visibleFrustum, portal, portalStack);
        }
    }

    if (!m_unk_94) {
        ++m_unk_8C;
        m_zoneSceneNode->setVisible(true);
        m_zoneSceneNode->setPosition(m_zoneSceneNode->getPosition());
        m_unk_94 = true;
    }
}

void CZone::onEvent(const IEvent *event, const EventManager *)
{
    if (m_unk_8C != 0) {
        if (event)
            raiseAsync(*event);
        return;
    }

    if (!MpManager::GetInstance()->IsMultiplayerGame())
        return;
    if (!MpManager::GetInstance()->IsServer())
        return;
    if (event)
        raiseAsync(*event);
}

void CZone::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_D4);
    short count;
    stream->Read(count);
    for (short index = 0; count > 0; --count) {
        int id;
        stream->Read(id);
        if (index >= m_unk_54.size())
            index = 0;

        CGameObject *object = m_unk_54[index];
        if (object->m_unk_54 == id) {
            stream->ReadBlockStart();
            object->SaveLoad(stream);
            stream->ReadBlockEnd();
            ++index;
            continue;
        }

        object = NULL;
        for (int i = static_cast<int>(m_unk_54.size()) - 1; i >= 0; --i) {
            CGameObject *candidate = m_unk_54[i];
            if (id == candidate->m_unk_54) {
                index = i;
                object = candidate;
                break;
            }
        }
        if (object) {
            stream->ReadBlockStart();
            object->SaveLoad(stream);
            stream->ReadBlockEnd();
        } else {
            object = CZonesManager::GetInstance()->FindObject(id);
            if (object) {
                stream->ReadBlockStart();
                object->SetZone(this);
                object->SaveLoad(stream);
                stream->ReadBlockEnd();
            } else {
                stream->SkipBlock();
            }
        }
    }
}

void CZone::AddObject(CGameObject *object)
{
    m_unk_60.push_back(object);
}

void CZone::RemoveObject(CGameObject *object)
{
    std::find(m_unk_6C.begin(), m_unk_6C.end(), object);
    m_unk_6C.push_back(object);
}

void CZone::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_D4);
    short count = m_unk_54.size();
    const int countPosition = stream->m_unk_C;
    stream->Write(count);
    for (std::vector<CGameObject *>::iterator it = m_unk_54.begin(); it != m_unk_54.end(); ++it) {
        if (!(*it)->m_pool) {
            stream->Write((*it)->m_unk_54);
            stream->WriteBlockStart();
            (*it)->SaveSave(stream);
            stream->WriteBlockEnd();
        } else {
            --count;
        }
    }

    const int endPosition = stream->m_unk_C;
    SetPosition(stream, countPosition);
    stream->Write(count);
    SetPosition(stream, endPosition);
}

void CZone::ForceVisible()
{
    if (m_unk_94)
        return;

    ++m_unk_8C;
    m_zoneSceneNode->setVisible(true);
    m_unk_94 = true;

    for (std::vector<CZone *>::iterator it = m_unk_104.begin(); it != m_unk_104.end(); ++it) {
        CZone *zone = *it;
        if (!zone->m_unk_94) {
            ++zone->m_unk_8C;
            zone->m_zoneSceneNode->setVisible(true);
            zone->m_unk_94 = true;
        }
    }
}

void CZone::SetBatchVisibility(const std::vector<void *> &segments, bool visible)
{
    if (!m_batchSceneNode) {
        printf("assert %s failed(%d) %s\n",
               "m_nodeStaticBatch", 0x51f,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Zones/Zone.cpp");
    }

    glitch::scene::CBatchSceneNode *sceneNode = m_batchSceneNode;
    for (std::vector<void *>::const_iterator it = segments.begin(); it != segments.end(); ++it) {
        glitch::scene::CBatchMesh *batchMesh = sceneNode->m_batchMesh.get();
        unsigned int segmentIndex = reinterpret_cast<unsigned int>(*it);
        glitch::scene::CBatchMesh::SSegmentInfo &segment = batchMesh->m_unk_14[segmentIndex];
        glitch::scene::CBatchMesh::SBatch &batch = batchMesh->m_unk_20[segment.m_unk_0];
        batchMesh->m_unk_8[0x20 + (batch.m_unk_C + segment.m_unk_4) * batchMesh->m_unk_70] = visible;
    }
}

void CZone::UpdateNavMeshVisibility()
{
    CNavMesh *navMesh = m_unk_D4 ? m_unk_D0 : m_unk_CC;
    if (navMesh != NULL)
        (m_unk_D4 ? m_unk_D0 : m_unk_CC)->SetVisible(CLevel::s_bDebugNavMesh);
}

void CZone::AddCoverPoints(const std::vector<CCoverPoint *> &coverPoints)
{
    const int count = coverPoints.size();
    if (count > 0) {
        for (int i = 0; i != count; ++i) {
            if (coverPoints[i]->Init(this)) {
                TCoverObject cover;
                cover.m_unk_0 = coverPoints[i];
                cover.m_unk_4 = FLT_MAX;
                m_unk_78.push_back(cover);
            }
        }
    }
}

static inline bool IsLess(int a, size_t b)
{
    return a < b;
}

CZone *CZone::CheckChangedZone(const std::vector<glitch::core::vector3df> &points)
{
    CZone *zone = this;
    for (int i = 0; i < static_cast<int>(points.size()) - 1; ++i)
        zone = zone->CheckChangedZone(points[i + 1], points[i], NULL);
    return zone;
}

void CZone::Draw()
{
    if (m_unk_8C == 0)
        return;

    for (std::vector<CGameObject *>::iterator object = m_unk_54.begin(); object != m_unk_54.end(); ++object)
        (*object)->Draw();

    const glitch::video::SColor occupied(0xff, 0xff, 0, 0);
    const glitch::video::SColor available(0xff, 0, 0, 0xff);
    for (std::list<TCoverObject>::iterator cover = m_unk_78.begin(); cover != m_unk_78.end(); ++cover) {
        const CCoverPoint *point = cover->m_unk_0;
        DebugRenderLine(glitch::core::line3df(point->m_unk_C, point->m_unk_C + glitch::core::vector3df(0.0f, 0.0f, 600.0f)), point->m_unk_0 ? occupied : available, true);
    }
}

CSpawnPointObject *CZone::FindSpawnPoint(int id)
{
    for (std::vector<CSpawnPointObject *>::const_iterator spawnPoint = m_unk_80.begin(); spawnPoint != m_unk_80.end(); ++spawnPoint) {
        if ((*spawnPoint)->m_unk_54 == id)
            return *spawnPoint;
    }
    return NULL;
}

CSpawnPointObject *CZone::FindFirstSpawnPointEnabled()
{
    for (std::vector<CSpawnPointObject *>::const_iterator spawnPoint = m_unk_80.begin(); spawnPoint != m_unk_80.end(); ++spawnPoint) {
        if ((*spawnPoint)->m_unk_218)
            return *spawnPoint;
    }
    return NULL;
}

CGameObject *CZone::FindObject(int id)
{
    for (std::vector<CGameObject *>::const_iterator object = m_unk_54.begin(); object != m_unk_54.end(); ++object) {
        if ((*object)->m_unk_54 == id)
            return *object;
    }
    return NULL;
}

CWayPointObject *CZone::GetWayPoint(int id)
{
    for (std::list<TWayPoint>::iterator it = m_unk_F0.begin(); it != m_unk_F0.end(); ++it) {
        CWayPointObject *wayPoint = it->m_unk_0;
        if (wayPoint->m_unk_4 == id)
            return wayPoint;
    }
    return NULL;
}

void CZone::CreateMetaZone(CTemplateMetaZone *metaZone)
{
    m_unk_44 = metaZone->CComponentBase::m_unk_4;
    m_zoneSceneNode->updateAbsolutePosition(false);
    m_zoneSceneNode->setID(m_unk_44);

    m_unk_F8.clear();
    const std::vector<CContainerZone> &zones = metaZone->CComponentMetaZone::m_unk_4;
    for (std::vector<CContainerZone>::const_iterator it = zones.begin(); it != zones.end(); ++it)
        m_unk_F8.push_back(it->m_unk_0);

    m_unk_4C = metaZone->m_unk_40;

    int zoneId = m_unk_44;
    CLevel *level = CLevel::GetLevel();
    if (level->ShouldLoadZone(zoneId))
        Load();
}

void CZone::Load()
{
    if (m_batchSceneNode)
        printf("assert %s failed(%d) %s\n", "!m_nodeStaticBatch", 0x129, ZONE_FILE);
    if (m_unk_4C.empty())
        return;

    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile(m_unk_4C.c_str());
    m_batchSceneNode = new glitch::scene::CBatchSceneNode(-1);
    m_zoneSceneNode->addChild(m_batchSceneNode);
    glitch::scene::CBatchMesh *mesh = m_batchSceneNode->m_batchMesh.get();
    if (mesh) {
        mesh->load(file, g_device->m_nullDriver, g_device->m_fileSystem.get(), NULL, &g_customColladaFactory);
        m_batchSceneNode->setup(false, g_device->m_nullDriver);
    }
    file->drop();
}

CZone *CZone::CheckChangedZone(const glitch::core::vector3df &start, const glitch::core::vector3df &end, const CZonePortal *ignoredPortal)
{
    CZone *result = this;
    for (std::vector<CZonePortal *>::iterator it = m_unk_98.begin(); it != m_unk_98.end(); ++it) {
        CZonePortal *portal = *it;
        if (portal == ignoredPortal)
            continue;
        glitch::core::vector3df point(0.0f, 0.0f, 0.0f);
        if (portal->PassedTroughPortal(start, end, &point) && (start - point).getLengthSQ() < FLT_MAX)
            result = portal->GetOtherZone(this)->CheckChangedZone(point, end, portal);
    }
    return result;
}

void CZone::AddSpawnPoint(CSpawnPointObject *spawnPoint)
{
    if (spawnPoint->m_unk_CC != this)
        m_unk_80.push_back(spawnPoint);
}

void CZone::AddPortal(CZonePortal *portal)
{
    if (!(portal->GetZone1() == this || portal->GetZone2() == this))
        printf("assert %s failed(%d) %s\n", "portal->GetZone1() == this || portal->GetZone2() == this", 0x1e9, ZONE_FILE);
    m_unk_98.push_back(portal);
}

CZone *CZone::CheckChangedZone(const glitch::core::vector3df &start, const glitch::core::vector3df &end, std::vector<CZone *> &zones, std::vector<glitch::core::vector3df> &points, const CZonePortal *ignoredPortal)
{
    const unsigned int count = zones.size();
    zones.push_back(this);
    points.push_back(end);

    CZone *result = this;
    for (std::vector<CZonePortal *>::iterator it = m_unk_98.begin(); it != m_unk_98.end(); ++it) {
        CZonePortal *portal = *it;
        if (portal == ignoredPortal)
            continue;
        glitch::core::vector3df point(0.0f, 0.0f, 0.0f);
        if (portal->PassedTroughPortal(start, end, &point)) {
            if ((start - point).getLengthSQ() < FLT_MAX) {
                while (IsLess(count, zones.size())) {
                    zones.pop_back();
                    points.pop_back();
                }
                zones.push_back(this);
                points.push_back(point);
                result = portal->GetOtherZone(this)->CheckChangedZone(point, end, zones, points, portal);
            }
        }
    }
    return result;
}

void CZone::OnBecomeActive()
{
    for (std::vector<CGameObject *>::iterator it = m_unk_54.begin(); it != m_unk_54.end(); ++it)
        (*it)->OnEvent(0x11, 0);
}

void CZone::OnBecomeInactive()
{
    for (std::vector<CGameObject *>::iterator it = m_unk_54.begin(); it != m_unk_54.end(); ++it)
        (*it)->OnEvent(0x12, 0);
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

void CZone::DetachObjectEvents()
{
    for (std::map<unsigned int, std::set<IEventRecv *> >::iterator it = m_unk_4.begin();
         it != m_unk_4.end(); ++it) {
        it->second.clear();
    }
}

CNavMesh *CZone::GetNavMesh() const
{
    if (m_unk_D4)
        return m_unk_D0;
    return m_unk_CC;
}

bool CZone::IsExterior() const
{
    return m_isExterior;
}

void CZone::UnregisterActive()
{
    --m_unk_8C;
}

void CZone::RegisterActive()
{
    ++m_unk_8C;
}

bool CZone::IsCollisionActive() const
{
    return true;
}

void CZone::SetInvisible()
{
    if (!m_unk_94)
        return;

    m_unk_94 = false;
    --m_unk_8C;
    m_zoneSceneNode->setVisible(false);
    m_unk_A4.clear();
    for (std::vector<CZonePortal *>::const_iterator portal = m_unk_98.begin(); std::vector<CZonePortal *>::const_iterator(portal) != std::vector<CZonePortal *>::const_iterator(m_unk_98.end()); portal++)
        (*portal)->GetOtherZone(this)->SetInvisible();
    for (std::vector<CZone *>::const_iterator zone = m_unk_104.begin(); std::vector<CZone *>::const_iterator(zone) != std::vector<CZone *>::const_iterator(m_unk_104.end()); zone++)
        (*zone)->SetInvisible();
}
