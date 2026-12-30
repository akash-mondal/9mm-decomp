#include "game/CZonePortal.h"
#include "game/CMemoryStream.h"
#include "game/CTemplatePortal.h"
#include "game/EvGenericParam.h"
#include "game/CZone.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CTemplateMetaZone.h"
#include "game/CTemplateZone.h"
#include "game/TCoverObject.h"
#include "game/CWayPointObject.h"
#include "game/CZoneSceneNode.h"
#include "game/GlobalEventManager.h"
#include "game/MpManager.h"
#include "game/TWayPoint.h"
#include "glitch/scene/SViewFrustum.h"
#include <algorithm>
#include <cstdio>
#include "game/CCoverPoint.h"
#include "game/CContainerZone.h"
#include "game/CNavMesh.h"
#include "game/CSpawnPointObject.h"
#include "glitch/core/line3d.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/scene/CBatchSceneNode.h"
#include "glitch/video/SColor.h"
#include "glitch/IDevice.h"
#include "glitch/collada/CColladaFactory.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/video/CNullDriver.h"

extern "C" void fn_0044465c(void *, void *);
namespace std {
template <>
_Rb_tree<const CZonePortal *, const CZonePortal *, _Identity<const CZonePortal *>, less<const CZonePortal *>, allocator<const CZonePortal *> >::~_Rb_tree()
{
    fn_0044465c(this, _M_begin());
}
}
typedef std::vector<std::pair<const CZone *, std::pair<const CZonePortal *, const CZonePortal *> > > PortalStack;
extern "C" void fn_00444584(PortalStack *, unsigned int);
extern "C" std::vector<CGameObject *>::iterator fn_00444428(
    std::vector<CGameObject *> *, std::vector<CGameObject *>::iterator);
extern "C" void fn_00443cf0(glitch::core::stringc *, const glitch::core::stringc &);
#define _GLIBCXX_EXPORT_TEMPLATE

void DebugRenderLine(const glitch::core::line3df &, const glitch::video::SColor &, bool);
struct IteratorCategory {
    unsigned char value;
};
extern "C" std::vector<CGameObject *>::iterator fn_00444e18(
    std::vector<CGameObject *>::iterator, std::vector<CGameObject *>::iterator,
    CGameObject **, IteratorCategory);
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

bool CZonePortal::NotOccluded(const CZonePortal *portal)
{
    return m_unk_6C.find(portal) == m_unk_6C.end();
}

int EvGenericParam::GetSize() const
{
    return 8;
}

CZone::CZone() : EventManager(), IEventRecv()
{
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
    fn_00443cf0(&m_unk_4C, zoneTemplate.m_unk_30);

    int zoneId = m_unk_44;
    CLevel *level = CLevel::GetLevel();
    if (level->ShouldLoadZone(zoneId))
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
    fn_00444584(&portalStack, 0x20);
    SetVisible(frustum, NULL, portalStack);
}

void CZone::AddObject(CGameObject *object)
{
    m_unk_60.push_back(object);
}

void CZone::RemoveObject(CGameObject *object)
{
    std::vector<CGameObject *>::iterator last = m_unk_6C.end();
    IteratorCategory category = {static_cast<unsigned char>(
        reinterpret_cast<unsigned int>(last.base()))};
    fn_00444e18(m_unk_6C.begin(), last, &object, category);
    m_unk_6C.push_back(object);
}

void CZone::SaveSave(CMemoryStream *stream)
{
    CMemoryStream *s = stream;
    s->Write(m_unk_D4);

    int objectCount = static_cast<int>(m_unk_54.size());
    int countPosition = s->m_unk_C;
    s->Write(static_cast<short>(objectCount));

    for (std::vector<CGameObject *>::iterator it = m_unk_54.begin(); it != m_unk_54.end(); ++it) {
        CGameObject *object = *it;
        if (object->m_pool) {
            --objectCount;
            continue;
        }

        s->Write(object->m_unk_54);
        s->WriteBlockStart();
        object->SaveSave(s);
        s->WriteBlockEnd();
    }

    int endPosition = s->m_unk_C;
    if (countPosition > s->m_unk_8) {
        printf("assert %s failed(%d) %s\n",
               "pos <= m_length", 0x19, "../../src/IO/Memory/MemoryStream.h");
    }
    s->m_unk_C = countPosition;
    s->Write(static_cast<short>(objectCount));

    if (endPosition > s->m_unk_8) {
        printf("assert %s failed(%d) %s\n",
               "pos <= m_length", 0x19, "../../src/IO/Memory/MemoryStream.h");
    }
    s->m_unk_C = endPosition;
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
        glitch::scene::CBatchMesh *batchMesh = sceneNode->m_batchMesh;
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
    const std::vector<CCoverPoint *> &points = coverPoints;
    int count = static_cast<int>(points.size());
    for (int i = 0; i < count; ++i) {
        CCoverPoint *point = points[i];
        if (point->Init(this)) {
            TCoverObject cover = {point, 3.4028235e+38f};
            m_unk_78.push_back(cover);
        }
    }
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
    if (!m_unk_8C)
        return;

    for (std::vector<CGameObject *>::iterator it = m_unk_54.begin(); it != m_unk_54.end(); ++it)
        (*it)->Draw();

    glitch::video::SColor occupied(0xff, 0xff, 0, 0);
    glitch::video::SColor free(0xff, 0, 0, 0xff);

    for (std::list<TCoverObject>::iterator it = m_unk_78.begin(); it != m_unk_78.end(); ++it) {
        CCoverPoint *coverPoint = it->m_unk_0;
        const glitch::video::SColor *color = coverPoint->m_unk_0 ? &occupied : &free;

        glitch::core::line3df line;
        line.start = coverPoint->m_unk_C;
        line.end.X = line.start.X + 0.0f;
        line.end.Y = line.start.Y + 0.0f;
        line.end.Z = line.start.Z + 600.0f;
        DebugRenderLine(line, *color, true);
    }
}

CSpawnPointObject *CZone::FindSpawnPoint(int id)
{
    for (std::vector<CSpawnPointObject *>::const_iterator it = m_unk_80.begin(); m_unk_80.end() != it; ++it) {
        CSpawnPointObject *spawnPoint = *it;
        if (spawnPoint->m_unk_54 == id)
            return spawnPoint;
    }
    return NULL;
}

CSpawnPointObject *CZone::FindFirstSpawnPointEnabled()
{
    for (std::vector<CSpawnPointObject *>::const_iterator it = m_unk_80.begin(); m_unk_80.end() != it; ++it) {
        CSpawnPointObject *spawnPoint = *it;
        if (spawnPoint->m_unk_218)
            return spawnPoint;
    }
    return NULL;
}

CGameObject *CZone::FindObject(int id)
{
    for (std::vector<CGameObject *>::const_iterator it = m_unk_54.begin(); !(it == m_unk_54.end()); ++it) {
        CGameObject *object = *it;
        if (object->m_unk_54 == id)
            return object;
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

    fn_00443cf0(&m_unk_4C, metaZone->m_unk_40);

    int zoneId = m_unk_44;
    CLevel *level = CLevel::GetLevel();
    if (level->ShouldLoadZone(zoneId))
        Load();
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

void CZone::AddSpawnPoint(CSpawnPointObject *spawnPoint)
{
    if (spawnPoint->m_unk_CC != this)
        m_unk_80.push_back(spawnPoint);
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


CZone::~CZone()
{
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