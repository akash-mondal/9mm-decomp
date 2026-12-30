#include "game/CEnemySpawnPointComponent.h"
#include "game/CComponentEnemySpawnPoint.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/GlobalEventManager.h"

static const unsigned int kEnemySpawnPointEvent = 0x25;

extern void *g_00521628;
extern void *g_00521670;

CEnemySpawnPointComponent::CEnemySpawnPointComponent(CGameObject *gameObject)
{
    IComponent::m_gameObject = gameObject;
    IComponent::m_unk_8 = 0;
    IComponent::m_unk_C = false;
    IComponent::m_unk_D = true;
    *reinterpret_cast<void **>(this) = &g_00521628;
    *reinterpret_cast<void **>(static_cast<IEventRecv *>(this)) = &g_00521670;
    m_componentEnemySpawnPoint = 0;
    m_unk_18 = 0;
    m_unk_1C = 0;

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(kEnemySpawnPointEvent, this);
}

CEnemySpawnPointComponent::~CEnemySpawnPointComponent()
{
    *reinterpret_cast<void **>(this) = &g_00521628;
    *reinterpret_cast<void **>(static_cast<IEventRecv *>(this)) = &g_00521670;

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

int CEnemySpawnPointComponent::GetType() const
{
    return 0x3b;
}

void CEnemySpawnPointComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

void CEnemySpawnPointComponent::SaveLoad(CMemoryStream *stream)
{
    DespawnEnemies();
    m_unk_18 = static_cast<short>(stream->ReadShort());
    m_unk_1C = static_cast<short>(stream->ReadShort());
    int enemyCount = static_cast<short>(stream->ReadShort());
    m_unk_D = stream->ReadBool();

    for (int i = 0; i < enemyCount; ++i) {
        int zoneId = stream->ReadInt();
        if (!CZonesManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56,
                   "../../src/Gameplay/Core/Zones/ZonesManager.h");
        }
        CZone *zone = CZonesManager::Singleton->FindZone(zoneId);
        int objectId = static_cast<short>(stream->ReadShort());
        CGameObject *object = CLevel::GetLevel()->GetElementById(objectId, true, true);
        object->SetZone(zone);
        object->SaveLoad(stream);
        m_unk_20.push_back(object);
        ++CLevel::GetLevel()->m_unk_250;
    }
}
