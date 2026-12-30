#define _GLIBCXX_EXPORT_TEMPLATE
#include "game/CZone.h"
#include "game/CCoverPoint.h"
#include "game/CContainerZone.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CNavMesh.h"
#include "game/CSpawnPointObject.h"
#include "game/CTemplateMetaZone.h"
#include "game/TCoverObject.h"
#include "game/TWayPoint.h"
#include "game/CWayPointObject.h"
#include "game/CZoneSceneNode.h"
#include "glitch/core/line3d.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/scene/CBatchSceneNode.h"
#include "glitch/video/SColor.h"
#include <cstdio>

void DebugRenderLine(const glitch::core::line3df &, const glitch::video::SColor &, bool);

struct IteratorCategory {
    unsigned char value;
};

extern "C" void fn_00443cf0(glitch::core::stringc *, const glitch::core::stringc &);
extern "C" std::vector<CGameObject *>::iterator fn_00444e18(
    std::vector<CGameObject *>::iterator, std::vector<CGameObject *>::iterator,
    CGameObject **, IteratorCategory);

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

CWayPointObject *CZone::GetWayPoint(int id)
{
    for (std::list<TWayPoint>::iterator it = m_unk_F0.begin(); it != m_unk_F0.end(); ++it) {
        CWayPointObject *wayPoint = it->m_unk_0;
        if (wayPoint->m_unk_4 == id)
            return wayPoint;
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

CSpawnPointObject *CZone::FindFirstSpawnPointEnabled()
{
    for (std::vector<CSpawnPointObject *>::const_iterator it = m_unk_80.begin(); m_unk_80.end() != it; ++it) {
        CSpawnPointObject *spawnPoint = *it;
        if (spawnPoint->m_unk_218)
            return spawnPoint;
    }
    return NULL;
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

CZone *CZone::CheckChangedZone(const std::vector<glitch::core::vector3df> &points)
{
    CZone *zone = this;
    for (int i = 0; i < static_cast<int>(points.size()) - 1; ++i)
        zone = zone->CheckChangedZone(points[i + 1], points[i], NULL);
    return zone;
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

void CZone::UpdateNavMeshVisibility()
{
    CNavMesh *navMesh = m_unk_D4 ? m_unk_D0 : m_unk_CC;
    if (navMesh != NULL)
        (m_unk_D4 ? m_unk_D0 : m_unk_CC)->SetVisible(CLevel::s_bDebugNavMesh);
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

void CZone::RemoveObject(CGameObject *object)
{
    std::vector<CGameObject *>::iterator last = m_unk_6C.end();
    IteratorCategory category = {static_cast<unsigned char>(
        reinterpret_cast<unsigned int>(last.base()))};
    fn_00444e18(m_unk_6C.begin(), last, &object, category);
    m_unk_6C.push_back(object);
}

void CZone::AddObject(CGameObject *object)
{
    m_unk_60.push_back(object);
}
