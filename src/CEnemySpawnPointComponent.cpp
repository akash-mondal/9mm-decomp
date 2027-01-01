#include "game/CComponentEnemySpawnPoint.h"
#include "game/CContainerNPC.h"
#include "game/CContainerWaypoint.h"
#include "game/CMemoryStream.h"
#include "game/CEnemySpawnPointComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/GlobalEventManager.h"
#include "game/IEvent.h"
#include "glitch/IDevice.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "game/CSoldierAIComponent.h"
#include "game/ILevelPool.h"
#include <algorithm>


DEFINED_IN_HEADER(CComponentEnemySpawnPoint::~CComponentEnemySpawnPoint() {})
static const unsigned int kEnemySpawnPointEvent = 0x25;
struct EnemySpawnPointEvent : IEvent {
    CGameObject *m_enemy;
};
extern glitch::IDevice *g_device;
extern float g_00474fb0;
extern void fn_004448de(std::vector<int>::iterator, std::vector<int>::iterator);

void CComponentEnemySpawnPoint::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != 0;
    m_unk_5 = stream->ReadChar() != 0;
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();

    int npcCount = stream->ReadInt();
    m_unk_14.clear();
    for (int i = 0; i < npcCount; ++i) {
        m_unk_14.push_back(CContainerNPC());
        m_unk_14.back().m_unk_0 = stream->ReadInt();
    }

    m_unk_20 = stream->ReadInt();

    int waypointCount = stream->ReadInt();
    m_unk_24.clear();
    for (int i = 0; i < waypointCount; ++i) {
        m_unk_24.push_back(CContainerWaypoint());
        m_unk_24.back().m_unk_0 = stream->ReadInt();
    }
}

CComponentEnemySpawnPoint::CComponentEnemySpawnPoint()
    : m_unk_14()
    , m_unk_24()
{
}

void CEnemySpawnPointComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

int CEnemySpawnPointComponent::GetType() const
{
    return 0x3b;
}

CEnemySpawnPointComponent::CEnemySpawnPointComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , IEventRecv()
    , m_componentEnemySpawnPoint(0)
    , m_unk_18(0)
    , m_unk_1C(0)
{
    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(kEnemySpawnPointEvent, this);
}

CEnemySpawnPointComponent::~CEnemySpawnPointComponent()
{
    DespawnEnemies();
    if (m_componentEnemySpawnPoint && m_componentEnemySpawnPoint != m_unk_8) {
        delete m_componentEnemySpawnPoint;
        m_componentEnemySpawnPoint = 0;
    }

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(kEnemySpawnPointEvent, this);
}

void CEnemySpawnPointComponent::SaveLoad(CMemoryStream *stream)
{
    int zoneId;
    CZone *zone;
    int objectId;
    CGameObject *object;

    DespawnEnemies();
    m_unk_18 = static_cast<short>(stream->ReadShort());
    m_unk_1C = static_cast<short>(stream->ReadShort());
    int enemyCount = static_cast<short>(stream->ReadShort());
    m_unk_D = stream->ReadBool();

    for (int i = 0; i < enemyCount; ++i) {
        zoneId = stream->ReadInt();
        if (CZonesManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56,
                   "../../src/Gameplay/Core/Zones/ZonesManager.h");
        }
        zone = CZonesManager::Singleton->FindZone(zoneId);
        objectId = static_cast<short>(stream->ReadShort());
        object = CLevel::GetLevel()->GetElementById(objectId, true, true);
        object->SetZone(zone);
        object->SaveLoad(stream);
        m_unk_20.push_back(object);
        ++CLevel::GetLevel()->m_unk_250;
    }
}

void CEnemySpawnPointComponent::Update(int delta)
{
    UpdateEnemies(delta);

    if (m_gameObject->m_unk_13C && m_gameObject->m_unk_CC->m_unk_8C > 0) {
        if (GetAliveEnemiesCount() < m_componentEnemySpawnPoint->m_unk_10)
            m_unk_18 += delta;

        const int maxSpawned = m_componentEnemySpawnPoint->m_unk_C;
        if (m_unk_1C < maxSpawned || maxSpawned <= 0) {
            if (GetAliveEnemiesCount() < m_componentEnemySpawnPoint->m_unk_10 &&
                m_unk_18 >= m_componentEnemySpawnPoint->m_unk_20) {
                CLevel *level = CLevel::GetLevel();
                CGameObject *enemy;
                if (level->m_unk_250 < level->m_unk_254 &&
                    !PlayerIsTooCloseToSpawn() &&
                    (!m_componentEnemySpawnPoint->m_unk_4 || !CameraIsLookingAtSpawnpoint()) &&
                    (enemy = SpawnEnemy()) != 0) {
                    ++m_unk_1C;
                    m_unk_20.push_back(enemy);
                    ++CLevel::GetLevel()->m_unk_250;
                }
            }
        }
    }
}

void CEnemySpawnPointComponent::UpdateEnemies(int)
{
    std::list<CGameObject *>::iterator it = m_unk_20.begin();
    while (it != m_unk_20.end()) {
        CGameObject *enemy = *it;
        if (!enemy->m_unk_13C) {
            enemy->SetZone(0);
            enemy->ReqInvalidate();
            it = m_unk_20.erase(it);
        } else {
            ++it;
        }
    }
}

void CEnemySpawnPointComponent::Init()
{
    m_unk_18 = 0;
    m_unk_1C = 0;
    DespawnEnemies();
    fn_004448de(m_unk_28.begin(), m_unk_28.end());
    fn_004448de(m_unk_34.begin(), m_unk_34.end());
}

void CEnemySpawnPointComponent::DespawnEnemies()
{
    std::list<CGameObject *>::iterator it = m_unk_20.begin();
    while (it != m_unk_20.end()) {
        CGameObject *enemy = *it;
        enemy->Enable(false);
        enemy->SetZone(0);
        enemy->ReqInvalidate();
        it = m_unk_20.erase(it);
        --CLevel::GetLevel()->m_unk_250;
    }
}

bool CEnemySpawnPointComponent::AllSpawnedEnemiesAreDead() const
{
    const bool blocked = m_gameObject->m_unk_13C && m_unk_1C < m_componentEnemySpawnPoint->m_unk_C;
    if (!blocked) {
        for (std::list<CGameObject *>::const_iterator it = m_unk_20.begin(); m_unk_20.end() != it; it++) {
            if ((*it)->IsDead())
                continue;
            return false;
        }
        return true;
    }
    return false;
}

void CEnemySpawnPointComponent::onEvent(const IEvent *event, const EventManager *)
{
    if (event->m_unk_4 != 0x25)
        return;

    CGameObject *enemy = static_cast<const EnemySpawnPointEvent *>(event)->m_enemy;
    std::list<CGameObject *>::iterator it = m_unk_20.begin();
    while (it != m_unk_20.end()) {
        if (*it == enemy) {
            it = m_unk_20.erase(it);
            --CLevel::GetLevel()->m_unk_250;
        } else {
            ++it;
        }
    }
}

void CEnemySpawnPointComponent::SaveSave(CMemoryStream *stream)
{
    stream->WriteShort(static_cast<short>(m_unk_18));
    stream->WriteShort(static_cast<short>(m_unk_1C));

    stream->WriteShort(static_cast<short>(m_unk_20.size()));

    stream->WriteBool(m_unk_D);

    for (std::list<CGameObject *>::iterator it = m_unk_20.begin(); it != m_unk_20.end(); ++it) {
        CGameObject *enemy = *it;
        stream->WriteInt(enemy->m_unk_CC->m_unk_44);
        stream->WriteShort(enemy->m_unk_7C);
        enemy->SaveSave(stream);
    }
}

void CEnemySpawnPointComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentEnemySpawnPoint = new CComponentEnemySpawnPoint;
        m_componentEnemySpawnPoint->Load(stream);
    } else {
        m_componentEnemySpawnPoint = static_cast<CComponentEnemySpawnPoint *>(m_unk_8);
    }

    if (!m_componentEnemySpawnPoint) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x3e,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/EnemySpawnPointComponent.cpp");
    }

    for (int i = 0; i < static_cast<int>(m_componentEnemySpawnPoint->m_unk_14.size()); ++i)
        m_unk_28.push_back(m_componentEnemySpawnPoint->m_unk_14[i].m_unk_0);

    for (int i = 0; i < static_cast<int>(m_componentEnemySpawnPoint->m_unk_24.size()); ++i)
        m_unk_34.push_back(m_componentEnemySpawnPoint->m_unk_24[i].m_unk_0);
}

extern float g_00474fb0 __attribute__((visibility("hidden")));

bool CEnemySpawnPointComponent::CameraIsLookingAtSpawnpoint() const
{
    const float cameraY =
        g_device->m_unk_1C->m_cameraSceneNode->getAbsoluteTransformation().M[13];
    const float cameraX =
        g_device->m_unk_1C->m_cameraSceneNode->getAbsoluteTransformation().M[12];
    const float radians =
        (90.0f + g_device->m_unk_1C->m_cameraSceneNode->getAbsoluteTransformation().getRotationDegrees().Z) *
        0.01745329251994329576923690768489f;
    const float cosValue = cosf(radians);
    const float sinValue = sinf(radians);
    const float dot =
        (cameraX - (cameraX + cosValue)) * (m_gameObject->m_unk_58.X - cameraX) +
        (cameraY - (cameraY + sinValue)) * (m_gameObject->m_unk_58.Y - cameraY);
    return !(g_00474fb0 < dot);
}

int CEnemySpawnPointComponent::GetAliveEnemiesCount() const
{
    int count = 0;
    for (std::list<CGameObject *>::const_iterator it = m_unk_20.begin(); it != m_unk_20.end(); ++it) {
        if (!(*it)->IsDead())
            ++count;
    }
    return count;
}

bool CEnemySpawnPointComponent::PlayerIsTooCloseToSpawn() const
{
    const float spawnRadius = static_cast<float>(m_componentEnemySpawnPoint->m_unk_8);
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    const glitch::core::vector3df &spawnPosition = m_gameObject->m_unk_58;
    const float deltaZ = spawnPosition.Z - player->m_unk_58.Z;
    const float deltaY = spawnPosition.Y - player->m_unk_58.Y;
    const float deltaX = spawnPosition.X - player->m_unk_58.X;
    return spawnRadius > __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
}

bool CEnemySpawnPointComponent::AllEnemiesAreSpawned() const
{
    return m_unk_1C >= m_componentEnemySpawnPoint->m_unk_C;
}

void CEnemySpawnPointComponent::ResetComponent()
{
    Init();
}

void CEnemySpawnPointComponent::ReInit()
{
    Init();
}


CGameObject *CEnemySpawnPointComponent::SpawnEnemy()
{
    CGameObject *enemy = NULL;
    int i = 0;

    while (i < static_cast<int>(m_unk_28.size())) {
        enemy = static_cast<ILevelPool *>(CLevel::GetLevel())->GetElementById(m_unk_28[i], true, true);
        if (enemy) {
            if (i + 1 < static_cast<int>(m_unk_28.size())) {
                std::rotate(m_unk_28.begin() + i, m_unk_28.begin() + i + 1, m_unk_28.end());
                break;
            }
        }
        ++i;
    }

    if (enemy) {
        m_unk_18 = 0;
        enemy->Init(NULL);
        enemy->ResetObject();
        enemy->SetPosition(m_gameObject->m_unk_58);
        enemy->SetRotation(m_gameObject->m_unk_64);
        enemy->ResetOldPosition();
        enemy->SetZone(m_gameObject->m_unk_CC);

        if (m_componentEnemySpawnPoint->m_unk_24.size() > 0) {
            CSoldierAIComponent *ai = static_cast<CSoldierAIComponent *>(enemy->GetComponent(0x2d));
            ai->m_unk_7C = 1;
            ai->StarRunningToWaypoint(m_unk_34[0]);
            ai->SetForceCover(m_componentEnemySpawnPoint->m_unk_5);
            if (m_componentEnemySpawnPoint->m_unk_24.size() >= 2) {
                std::rotate(m_unk_34.begin(), m_unk_34.begin() + 1, m_unk_34.end());
            }
        }
    }

    return enemy;
}
