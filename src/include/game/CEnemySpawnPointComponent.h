#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"
#include "game/IEventRecv.h"

// size 0x40
struct CEnemySpawnPointComponent : IComponent, IEventRecv {
    virtual ~CEnemySpawnPointComponent(); // slot +0x00 0x9b7ae
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x9baf6
    virtual void Load(CMemoryStream *); // slot +0x10 0x9b0b6
    virtual void Init(); // slot +0x14 0x9b4dc
    virtual void ReInit(); // slot +0x18 0x9aecc
    virtual void ResetComponent(); // slot +0x1C 0x9aeda
    virtual void Update(int); // slot +0x20 0x9b57e
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0x9b17c
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0x9b682
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0x9bb00
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x3C 0x9b230

    CEnemySpawnPointComponent(CGameObject *); // 0x9b8b8
    bool AllEnemiesAreSpawned() const; // 0x9aee8
    bool PlayerIsTooCloseToSpawn() const; // 0x9af00
    int GetAliveEnemiesCount() const; // 0x9af70
    bool CameraIsLookingAtSpawnpoint() const; // 0x9afa6
    bool AllSpawnedEnemiesAreDead() const; // 0x9b28e
    CGameObject *SpawnEnemy(); // 0x9b2e2
    void DespawnEnemies(); // 0x9b476
    void UpdateEnemies(int); // 0x9b526

    CComponentEnemySpawnPoint *m_componentEnemySpawnPoint; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    std::list<CGameObject *> m_unk_20; // +0x20
    std::vector<int> m_unk_28; // +0x28
    std::vector<int> m_unk_34; // +0x34
};
SIZE_IS(CEnemySpawnPointComponent, 0x40);
AT(CEnemySpawnPointComponent, m_componentEnemySpawnPoint, 0x14);
AT(CEnemySpawnPointComponent, m_unk_20, 0x20);
AT(CEnemySpawnPointComponent, m_unk_34, 0x34);
