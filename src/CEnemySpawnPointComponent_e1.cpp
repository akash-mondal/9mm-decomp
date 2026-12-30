#include "game/CEnemySpawnPointComponent.h"
#include "game/CComponentEnemySpawnPoint.h"
#include "game/CContainerNPC.h"
#include "game/CContainerWaypoint.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/IEvent.h"
#include "game/CZone.h"
#include "game/CMemoryStream.h"
#include "glitch/IDevice.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include <algorithm>

struct EnemySpawnPointEvent : IEvent {
    CGameObject *m_enemy;
};

extern glitch::IDevice **g_00514658;
extern float g_00474fb0;

void CEnemySpawnPointComponent::ReInit()
{
    Init();
}

void CEnemySpawnPointComponent::ResetComponent()
{
    Init();
}

bool CEnemySpawnPointComponent::AllEnemiesAreSpawned() const
{
    return m_unk_1C >= m_componentEnemySpawnPoint->m_unk_C;
}

bool CEnemySpawnPointComponent::PlayerIsTooCloseToSpawn() const
{
    const glitch::core::vector3df &spawnPosition = m_gameObject->m_unk_58;
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    const float deltaX = spawnPosition.X - player->m_unk_58.X;
    const float deltaY = spawnPosition.Y - player->m_unk_58.Y;
    const float deltaZ = spawnPosition.Z - player->m_unk_58.Z;
    const float spawnRadius = static_cast<float>(m_componentEnemySpawnPoint->m_unk_8);
    const float distance = __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
    return distance < spawnRadius;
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

bool CEnemySpawnPointComponent::CameraIsLookingAtSpawnpoint() const
{
    const float cameraY =
        (*g_00514658)->m_unk_1C->m_cameraSceneNode->getAbsoluteTransformation().M[13];
    const float cameraX =
        (*g_00514658)->m_unk_1C->m_cameraSceneNode->getAbsoluteTransformation().M[12];
    const glitch::core::vector3df rotation =
        (*g_00514658)->m_unk_1C->m_cameraSceneNode->getAbsoluteTransformation().getRotationDegrees();
    const float radians = (rotation.Z + 90.0f) * 0.01745329f;
    const float dot =
        (cameraX - (cameraX + cosf(radians))) * (m_gameObject->m_unk_58.X - cameraX) +
        (cameraY - (cameraY + sinf(radians))) * (m_gameObject->m_unk_58.Y - cameraY);
    return !(g_00474fb0 < dot);
}

void CEnemySpawnPointComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentEnemySpawnPoint = new CComponentEnemySpawnPoint();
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

void CEnemySpawnPointComponent::SaveSave(CMemoryStream *stream)
{
    stream->WriteShort(static_cast<short>(m_unk_18));
    stream->WriteShort(static_cast<short>(m_unk_1C));

    int enemyCount = 0;
    for (std::list<CGameObject *>::const_iterator it = m_unk_20.begin(); it != m_unk_20.end(); ++it)
        ++enemyCount;
    stream->WriteShort(static_cast<short>(enemyCount));

    stream->WriteBool(m_unk_D);

    for (std::list<CGameObject *>::iterator it = m_unk_20.begin(); it != m_unk_20.end(); ++it) {
        CGameObject *enemy = *it;
        stream->WriteInt(enemy->m_unk_CC->m_unk_44);
        stream->WriteShort(enemy->m_unk_7C);
        enemy->SaveSave(stream);
    }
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

bool CEnemySpawnPointComponent::AllSpawnedEnemiesAreDead() const
{
    if (m_gameObject->m_unk_13C && m_unk_1C < m_componentEnemySpawnPoint->m_unk_C)
        return false;

    for (std::list<CGameObject *>::const_iterator it = m_unk_20.begin(); it != m_unk_20.end(); ++it) {
        if (!(*it)->IsDead())
            return false;
    }
    return true;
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

void CEnemySpawnPointComponent::Init()
{
    m_unk_18 = 0;
    m_unk_1C = 0;
    DespawnEnemies();
    std::random_shuffle(m_unk_28.begin(), m_unk_28.end());
    std::random_shuffle(m_unk_34.begin(), m_unk_34.end());
}

void CEnemySpawnPointComponent::UpdateEnemies(int)
{
    std::list<CGameObject *>::iterator it = m_unk_20.begin();
    while (it != m_unk_20.end()) {
        CGameObject *enemy = *it;
        if (enemy->m_unk_13C) {
            ++it;
        } else {
            enemy->SetZone(0);
            enemy->ReqInvalidate();
            it = m_unk_20.erase(it);
        }
    }
}

void CEnemySpawnPointComponent::Update(int delta)
{
    UpdateEnemies(delta);

    if (!m_gameObject->m_unk_13C || m_gameObject->m_unk_CC->m_unk_8C <= 0)
        return;

    if (GetAliveEnemiesCount() < m_componentEnemySpawnPoint->m_unk_10)
        m_unk_18 += delta;

    const int maxSpawned = m_componentEnemySpawnPoint->m_unk_C;
    if (maxSpawned > 0 && m_unk_1C >= maxSpawned)
        return;

    if (GetAliveEnemiesCount() >= m_componentEnemySpawnPoint->m_unk_10)
        return;
    if (m_unk_18 < m_componentEnemySpawnPoint->m_unk_20)
        return;

    CLevel *level = CLevel::GetLevel();
    if (level->m_unk_250 >= level->m_unk_254)
        return;
    if (PlayerIsTooCloseToSpawn())
        return;
    if (m_componentEnemySpawnPoint->m_unk_4 && CameraIsLookingAtSpawnpoint())
        return;

    CGameObject *enemy = SpawnEnemy();
    if (!enemy)
        return;

    ++m_unk_1C;
    m_unk_20.push_back(enemy);
    ++CLevel::GetLevel()->m_unk_250;
}
