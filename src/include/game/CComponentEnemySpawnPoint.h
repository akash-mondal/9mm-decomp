#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerNPC.h"
#include "game/CContainerWaypoint.h"

// size 0x30
struct CComponentEnemySpawnPoint : IComponentBase {
    HEADER_INLINE virtual ~CComponentEnemySpawnPoint() HEADER_EMPTY_BODY // slot +0x00 0x9bcea

    HEADER_INLINE CComponentEnemySpawnPoint(); // 0x9bb0e
    HEADER_INLINE void Load(CMemoryStream *); // 0x9c004

    bool m_unk_4; // +0x4
    bool m_unk_5; // +0x5
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    std::vector<CContainerNPC> m_unk_14; // +0x14
    int m_unk_20; // +0x20
    std::vector<CContainerWaypoint> m_unk_24; // +0x24
};
SIZE_IS(CComponentEnemySpawnPoint, 0x30);
AT(CComponentEnemySpawnPoint, m_unk_4, 0x4);
AT(CComponentEnemySpawnPoint, m_unk_10, 0x10);
AT(CComponentEnemySpawnPoint, m_unk_24, 0x24);
