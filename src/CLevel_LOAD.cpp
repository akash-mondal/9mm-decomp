
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CAIController.h"
#include "game/CBulletTime.h"
#include "game/CCollisionManager.h"
#include "game/CComponentLevelProperties.h"
#include "game/CContainerFlare.h"
#include "game/CContainerGroup.h"
#include "game/CContainerMetaZone.h"
#include "game/CContainerZone_.h"
#include "game/CCustomSkyBoxSceneNode.h"
#include "game/CDoorComponent.h"
#include "game/CGameCamera.h"
#include "game/CGameObjectManager.h"
#include "game/CGameProgress.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CNavMesh.h"
#include "game/CSpawnPointObject.h"
#include "game/CTemplateLevelPool.h"
#include "game/CTemplateMetaZone.h"
#include "game/CTemplateSkyBox.h"
#include "game/CTemplateSpawnpoint.h"
#include "game/CTemplateSun.h"
#include "game/CTemplateZone.h"
#include "game/CTemplateZonesOcclusion.h"
#include "game/CWayPointObject.h"
#include "game/CZone.h"
#include "game/CZonePortal.h"
#include "game/CZonesManager.h"
#include "game/GS_IngameLoading.h"
#include "game/LensFlareSceneNode.h"
#include "game/MpManager.h"
#include "game/SReloadTask.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Timer.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CTextureManager.h"
#include <algorithm>
#include "functions.h"

extern C9mmSceneManager *g_sceneManager;
extern glitch::IDevice *g_device;

#define LEVEL_LOAD_FILE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Level/Level_LOAD.cpp"

enum { LEVEL_FILE_MAGIC = 0x4E56, LEVEL_FILE_VERSION = 3 };
enum { OBJECTS_PER_LOAD_STEP = 30, RELOAD_STEP_TIME = 50 };

enum {
    RELOAD_UNLOAD_ZONE,
    RELOAD_LOAD_ZONE,
    RELOAD_LOAD_OBJECT,
    RELOAD_INIT_ZONE_1,
    RELOAD_INIT_ZONES,
    RELOAD_INIT_ZONE_2,
    RELOAD_UPDATE_LISTS,
    RELOAD_FINISH
};

// object types of a level file
enum {
    LEVEL_OBJECT_POOL = 0x1,
    LEVEL_OBJECT_NAVMESH_OLD = 0x3E9,
    LEVEL_OBJECT_AI_GROUP = 0x401,
    LEVEL_OBJECT_OCCLUSION = 0xBB9,
    LEVEL_OBJECT_META_ZONE = 0xBBA,
    LEVEL_OBJECT_IGNORED = 0x34CA,
    LEVEL_OBJECT_SUN = 0x3503,
    LEVEL_OBJECT_PROPERTIES = 0x3504,
    LEVEL_OBJECT_NAVMESH = 0x350B,
    LEVEL_OBJECT_PORTAL = 0x3517,
    LEVEL_OBJECT_SKYBOX = 0x3519,
    LEVEL_OBJECT_SPAWN_POINT = 0x351C,
    LEVEL_OBJECT_COMPONENT_POOL = 0x351E,
    LEVEL_OBJECT_WAYPOINT = 0x3528,
    LEVEL_OBJECT_ZONE = 0x352C,
    LEVEL_OBJECT_DOOR = 0x4E21
};

bool CLevel::IsReloading()
{
    return m_isReloading;
}

void CLevel::RunSpawnScript(int script)
{
    m_unk_394 = script;
}

bool CLevel::ShouldLoadZone(int zoneId)
{
    if (m_unk_334 < 0)
        return true;
    if (static_cast<unsigned int>(m_unk_334) >= m_unk_360.size())
        printf("assert %s failed(%d) %s\n", "m_currentZoneGroup < m_zoneGroups.size()", 0x268, LEVEL_LOAD_FILE);
    return std::find(m_unk_354.begin(), m_unk_354.end(), zoneId) != m_unk_354.end();
}

void CLevel::ReloadRequest(bool showLoading)
{
    m_isReloading = true;
    if (showLoading)
        Application::GetInstance()->m_gxStateStack.PushState(new GS_IngameLoading(false));
}

int CLevel::LoadRawLvl(const char *fileName)
{
    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile(fileName);
    if (!file) {
        printf("assert %s failed(%d) %s\n", "false && \"Level load failed\"", 0x8C, LEVEL_LOAD_FILE);
        return -1;
    }
    const int size = file->getSize();
    char *data = new char[size];
    file->read(data, size);
    file->drop();
    m_memoryStream = new CMemoryStream(data, size, true);
    if (static_cast<short>(m_memoryStream->ReadShort()) != LEVEL_FILE_MAGIC)
        return -1;
    const short version = m_memoryStream->ReadShort();
    if (version != LEVEL_FILE_VERSION) {
        if (version < LEVEL_FILE_VERSION)
            printf("assert %s failed(%d) %s\n", "false && \"Rebuild Resources\"", 0xA7, LEVEL_LOAD_FILE);
        else
            printf("assert %s failed(%d) %s\n", "false && \"Update Game Exe\"", 0xAB, LEVEL_LOAD_FILE);
        return -1;
    }
    const int count = m_memoryStream->ReadInt();
    m_zone = NULL;
    return count;
}

bool CLevel::ReloadDone()
{
    if (m_instance)
        return !m_instance->m_isReloading;
    return true;
}

void CLevel::ReloadInit()
{
    if (!m_unk_36C.empty())
        printf("assert %s failed(%d) %s\n", "m_reloadTasks.empty()", 0x2C6, LEVEL_LOAD_FILE);

    for (std::vector<int>::const_iterator it = m_unk_348.begin(); it != m_unk_348.end(); ++it) {
        CZone *zone = CZonesManager::GetInstance()->FindZone(*it);
        if (zone)
            m_unk_36C.push(SReloadTask(RELOAD_UNLOAD_ZONE, zone));
    }

    std::vector<CZone *> zones;
    for (std::vector<int>::const_iterator it = m_unk_354.begin(); it != m_unk_354.end(); ++it) {
        CZone *zone = CZonesManager::GetInstance()->FindZone(*it);
        if (zone)
            zones.push_back(zone);
    }

    g_device->m_nullDriver->removeUnused();
    for (std::vector<CZone *>::iterator it = zones.begin(); it != zones.end(); ++it)
        m_unk_36C.push(SReloadTask(RELOAD_LOAD_ZONE, *it));

    const int objectCount = LoadRawLvl(m_unk_6C.c_str());
    for (int i = 0; i < objectCount; ++i)
        m_unk_36C.push(SReloadTask(RELOAD_LOAD_OBJECT, NULL));

    for (std::vector<CZone *>::iterator it = zones.begin(); it != zones.end(); ++it)
        m_unk_36C.push(SReloadTask(RELOAD_INIT_ZONE_1, *it));
    for (std::vector<CZone *>::iterator it = zones.begin(); it != zones.end(); ++it)
        m_unk_36C.push(SReloadTask(RELOAD_INIT_ZONE_1, *it));
    for (std::vector<CZone *>::iterator it = zones.begin(); it != zones.end(); ++it)
        m_unk_36C.push(SReloadTask(RELOAD_INIT_ZONE_2, *it));
    for (std::vector<CZone *>::iterator it = zones.begin(); it != zones.end(); ++it)
        m_unk_36C.push(SReloadTask(RELOAD_UPDATE_LISTS, *it));
    m_unk_36C.push(SReloadTask(RELOAD_FINISH, NULL));
}

void CLevel::ObjectLoadingFinished()
{
    // zones that stay loaded, and the new ones
    std::vector<int> remaining(m_unk_33C.size() - m_unk_348.size());
    std::set_difference(m_unk_33C.begin(), m_unk_33C.end(), m_unk_348.begin(), m_unk_348.end(), remaining.begin());
    m_unk_33C.resize(remaining.size() + m_unk_354.size());
    std::set_union(remaining.begin(), remaining.end(), m_unk_354.begin(), m_unk_354.end(), m_unk_33C.begin());
    m_unk_348.clear();
    m_unk_354.clear();
    m_unk_330 = false;
}

void CLevel::SetZoneGroup(int groupIndex, bool reload, bool showLoading)
{
    if (m_unk_334 == groupIndex || groupIndex < 0 || static_cast<unsigned int>(groupIndex) >= m_unk_360.size())
        return;
    m_unk_334 = groupIndex;
    std::vector<int> &group = m_unk_360[groupIndex];

    // zones to unload: loaded now, not in the new group
    m_unk_348.resize(m_unk_33C.size());
    std::vector<int>::iterator last = std::set_difference(m_unk_33C.begin(), m_unk_33C.end(), group.begin(), group.end(), m_unk_348.begin());
    m_unk_348.resize(last - m_unk_348.begin());

    // zones to load: in the new group, not loaded yet
    m_unk_354.resize(group.size());
    last = std::set_difference(group.begin(), group.end(), m_unk_33C.begin(), m_unk_33C.end(), m_unk_354.begin());
    m_unk_354.resize(last - m_unk_354.begin());

    if (reload)
        ReloadRequest(showLoading);
}

int CLevel::InitLoading(const char *fileName)
{
    if (!CBulletTime::Singleton) {
        new CBulletTime();
        if (MpManager::GetInstance()->IsMultiplayerGame())
            CBulletTime::GetInstance()->SetEnabled(false);
    }

    const short count = LoadRawLvl(fileName);
    m_collisionManager = new CCollisionManager();
    if (!CZonesManager::Singleton)
        new CZonesManager();
    m_zonesManager = CZonesManager::GetInstance();

    glitch::io::IFileSystem *fileSystem = g_device->m_fileSystem.get();
    m_unk_6C = fileSystem->getFileBasename(fileName, false);
    m_unk_6C += ".lvc";
    return count;
}

inline CComponentLevelProperties::CComponentLevelProperties() {}

static inline int IsZoneLoaded(CLevel *level)
{
    return level->m_zone ? level->ShouldLoadZone(level->m_zone->m_unk_44) : level->m_unk_330;
}

bool CLevel::LoadNextObject()
{
    if (!m_memoryStream)
        return false;
    const int type = m_memoryStream->ReadInt();
    if (type == -1)
        return false;
    const int size = m_memoryStream->ReadInt();

    switch (type) {
    case LEVEL_OBJECT_ZONE:
        if (!m_unk_330) {
            CTemplateZone zone;
            zone.Load(m_memoryStream);
            m_zone = CZonesManager::GetInstance()->FindZone(zone.m_unk_4);
        } else {
            CZone *zone = new CZone();
            zone->Create(m_memoryStream);
            m_zonesManager->AddZone(zone);
            zone->m_unk_C8 = m_collisionManager->AddCollisionZone(zone);
            m_zone = zone;
        }
        break;

    case LEVEL_OBJECT_META_ZONE:
        if (!m_unk_330) {
            CTemplateMetaZone zone;
            zone.Load(m_memoryStream);
            m_zone = CZonesManager::GetInstance()->FindZone(zone.CComponentBase::m_unk_4);
        } else {
            CZone *zone = new CZone();
            zone->CreateMetaZone(m_memoryStream);
            zone->m_unk_C8 = m_collisionManager->AddCollisionZone(zone);
            m_zonesManager->AddZone(zone);
            m_zone = zone;
        }
        break;

    case LEVEL_OBJECT_PORTAL:
        if (!m_unk_330) {
            m_memoryStream->Skip(size);
        } else {
            CZonePortal *portal = new CZonePortal();
            portal->Create(m_memoryStream);
            m_zonesManager->AddPortal(portal);
        }
        break;

    case LEVEL_OBJECT_OCCLUSION:
        if (!m_unk_330) {
            m_memoryStream->Skip(size);
        } else {
            CTemplateZonesOcclusion occlusion;
            occlusion.Load(m_memoryStream);
            m_zonesManager->AddOcclusion(occlusion.m_unk_4, occlusion.m_unk_8);
        }
        break;

    case LEVEL_OBJECT_POOL:
        if (!m_unk_330) {
            m_memoryStream->Skip(size);
        } else {
            CTemplateLevelPool pool;
            pool.Load(m_memoryStream);
            ILevelPool::m_gameObjectManager = CLevel::m_gameObjectManager;
            if (pool.m_unk_14)
                ILevelPool::Load(CLevel::m_gameObjectManager->GetComponentTemplateFromObject(LEVEL_OBJECT_COMPONENT_POOL, 0x38));
            ILevelPool::Load(&pool);
            InitPools();
        }
        break;

    case LEVEL_OBJECT_PROPERTIES:
        if (!m_unk_330) {
            m_memoryStream->Skip(size);
        } else {
            if (!m_componentLevelProperties) {
                m_componentLevelProperties = new CComponentLevelProperties();
                m_componentLevelProperties->Load(m_memoryStream);
                if (m_componentLevelProperties->m_unk_5C.begin() != m_componentLevelProperties->m_unk_5C.end()) {
                    for (int i = 0; i < m_componentLevelProperties->m_unk_5C.size(); ++i) {
                        std::vector<int> zones;
                        for (int j = 0; j < m_componentLevelProperties->m_unk_5C[i].m_unk_0.size(); ++j)
                            zones.push_back(m_componentLevelProperties->m_unk_5C[i].m_unk_0[j].m_unk_0);
                        for (int j = 0; j < m_componentLevelProperties->m_unk_5C[i].m_unk_C.size(); ++j)
                            zones.push_back(m_componentLevelProperties->m_unk_5C[i].m_unk_C[j].m_unk_0);
                        std::sort(zones.begin(), zones.end());
                        m_unk_360.push_back(zones);
                    }
                }
                SetZoneGroup(CGameProgress::GetInstance()->m_unk_4, false, false);
                ResetFog();
            }
        }
        break;

    case LEVEL_OBJECT_SKYBOX:
        if (!m_unk_330) {
            m_memoryStream->Skip(size);
        } else {
            CTemplateSkyBox skyBox;
            skyBox.Load(m_memoryStream);
            CCustomSkyBoxSceneNode *node = new CCustomSkyBoxSceneNode(skyBox.m_unk_4.c_str(), skyBox.m_unk_C);
            node->setIgnoreCamZ(skyBox.m_unk_8);
            g_sceneManager->m_globalRootSceneNode->addChild(node);
            m_unk_1E8.push_back(std::pair<int, glitch::scene::ISceneNode *>(skyBox.m_unk_C, node));
            node->drop();
        }
        break;

    case LEVEL_OBJECT_SUN:
        if (!m_unk_330) {
            m_memoryStream->Skip(size);
        } else {
            CTemplateSun sun;
            sun.Load(m_memoryStream);
            m_unk_1E0 = 0;
            m_lensFlareSceneNode = new LensFlareSceneNode(sun.CComponentBase::m_unk_4);
            g_sceneManager->m_globalRootSceneNode->addChild(m_lensFlareSceneNode);
            glitch::core::vector3df position(0.0f, sun.m_unk_C, 0.0f);
            position.rotateYZBy(sun.CComponentLensFlare::m_unk_8, glitch::core::vector3df());
            position.rotateXYBy(sun.CComponentLensFlare::m_unk_4, glitch::core::vector3df());
            m_lensFlareSceneNode->SetInitialPos(position);
            m_lensFlareSceneNode->SetFixed(false);
            m_lensFlareSceneNode->SetScale(sun.m_unk_10);
            for (int i = 0; i < sun.CComponentLensFlare::m_unk_14.size(); ++i) {
                const CContainerFlare &flare = sun.CComponentLensFlare::m_unk_14[i];
                m_lensFlareSceneNode->AddBillboard(
                    g_device->m_nullDriver->m_textureManager->getTexture(flare.m_unk_0.c_str(), NULL),
                    flare.m_unk_4, flare.m_unk_8, flare.m_unk_C);
            }
            m_lensFlareSceneNode->drop();
        }
        break;

    case LEVEL_OBJECT_NAVMESH_OLD:
    case LEVEL_OBJECT_NAVMESH:
        if (!IsZoneLoaded(this)) {
            m_memoryStream->Skip(size);
        } else {
            CNavMesh *navMesh = new CNavMesh();
            navMesh->Create(m_memoryStream);
            std::vector<glitch::core::vector3df> vertices;
            navMesh->GetVertices(vertices);
            std::vector<unsigned short> indices;
            navMesh->GetIndices(indices);
            if (vertices.size() > 0) {
                if (!m_zone->GetNavMesh())
                    m_zone->m_unk_CC = navMesh;
                else
                    m_zone->m_unk_D0 = navMesh;
            }
        }
        break;

    case LEVEL_OBJECT_SPAWN_POINT:
        if (!(IsZoneLoaded(this))) {
            CTemplateSpawnpoint spawnPoint;
            spawnPoint.Load(m_memoryStream);
            if (spawnPoint.m_unk_2D) {
                m_unk_88 = spawnPoint.m_unk_4;
                CSpawnPointObject::startPointSet[0] = true;
            }
            return true;
        } else {
            CSpawnPointObject *spawnPoint = new CSpawnPointObject();
            spawnPoint->Create(m_memoryStream);
            if (spawnPoint->IsLevelStartPoint()) {
                m_unk_84 = spawnPoint->m_unk_54;
                m_unk_88 = m_unk_84;
                CSpawnPointObject::startPointSet[0] = true;
            }
            m_zone->AddSpawnPoint(spawnPoint);
        }
        break;

    case LEVEL_OBJECT_WAYPOINT:
        if (!IsZoneLoaded(this)) {
            m_memoryStream->Skip(size);
        } else {
            CWayPointObject *wayPoint = new CWayPointObject(m_zone);
            wayPoint->Create(m_memoryStream);
            m_zone->AddWayPoint(wayPoint);
        }
        break;

    case LEVEL_OBJECT_AI_GROUP:
        if (!m_unk_330)
            m_memoryStream->Skip(size);
        else
            CAIController::GetInstance()->CreateGroup(m_memoryStream->ReadInt());
        break;

    case LEVEL_OBJECT_DOOR: {
        CGameObject *object = CLevel::m_gameObjectManager->CreateObject(LEVEL_OBJECT_DOOR, m_memoryStream, NULL);
        CDoorComponent *door = static_cast<CDoorComponent *>(object->GetComponent(0x2B));
        const bool isGlobal = door && door->m_unk_18 > 0;
        if (isGlobal) {
            if (!m_unk_330)
                delete object;
            else
                GetZonesManager()->AddGlobalObject(object);
        } else if (!IsZoneLoaded(this)) {
            delete object;
        } else {
            glitch::scene::ISceneNode *root = g_sceneManager->m_globalRootSceneNode;
            root->removeChild(object->GetSceneNode());
            object->SetZone(m_zone);
        }
        break;
    }

    case LEVEL_OBJECT_IGNORED:
        m_memoryStream->Skip(size);
        break;

    default:
        if (!IsZoneLoaded(this))
            m_memoryStream->Skip(size);
        else
            CLevel::m_gameObjectManager->CreateObject(type, m_memoryStream, m_zone);
        break;
    }

    return true;
}

bool CLevel::ReloadStep()
{
    const unsigned int start = glitch::os::Timer::getRealTime();
    while (glitch::os::Timer::getRealTime() < start + RELOAD_STEP_TIME) {
        if (m_unk_36C.empty())
            return true;

        const SReloadTask task = m_unk_36C.front();
        m_unk_36C.pop();
        switch (task.m_unk_0) {
        case RELOAD_UNLOAD_ZONE:
            task.m_zone->Unload(false);
            break;
        case RELOAD_LOAD_ZONE:
            task.m_zone->Load();
            break;
        case RELOAD_LOAD_OBJECT:
            LoadNextObject();
            break;
        case RELOAD_INIT_ZONE_1:
            task.m_zone->Init1();
            break;
        case RELOAD_INIT_ZONES:
            task.m_zone->InitZones();
            break;
        case RELOAD_INIT_ZONE_2:
            task.m_zone->Init2();
            break;
        case RELOAD_UPDATE_LISTS:
            task.m_zone->UpdateAddRemoveLists();
            break;
        case RELOAD_FINISH:
            if (m_memoryStream) {
                delete m_memoryStream;
                m_memoryStream = NULL;
            }
            ObjectLoadingFinished();
            m_isReloading = false;
            break;
        }
    }
    return false;
}

bool CLevel::LoadStep()
{
    for (int i = 0; i < OBJECTS_PER_LOAD_STEP; ++i) {
        if (!LoadNextObject()) {
            ObjectLoadingFinished();
            return false;
        }
    }
    return true;
}
