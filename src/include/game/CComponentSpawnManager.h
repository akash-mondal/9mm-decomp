#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerEnemySpawn.h"
#include "game/CContainerWave.h"

// size 0x1C
struct CComponentSpawnManager : IComponentBase {
    HEADER_INLINE virtual ~CComponentSpawnManager() HEADER_EMPTY_BODY // slot +0x00 0xf6d48

    HEADER_INLINE CComponentSpawnManager(); // 0xf5f1e
    HEADER_INLINE void Load(CMemoryStream *); // 0xf79c8

    std::vector<CContainerEnemySpawn> m_unk_4; // +0x4
    std::vector<CContainerWave> m_unk_10; // +0x10
};
SIZE_IS(CComponentSpawnManager, 0x1C);
AT(CComponentSpawnManager, m_unk_4, 0x4);
AT(CComponentSpawnManager, m_unk_10, 0x10);
