#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/SourceRoot.h"

// size 0x18
struct CEffectsManager {
    CEffectsManager(); // 0xe694c
    CMemoryStream *GetEffectStream(const char *); // 0xe68d8
    int Deserialize(const char *); // 0xe69da

    static CEffectsManager *Singleton; // 0x518c0c
    static CEffectsManager *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 36, SOURCE_ROOT "../../src/Gameplay/Core/EffectsManager.h");
        return Singleton;
    }

    int m_unk_0; // +0x0
    int *m_unk_4; // +0x4
    std::vector<char *> m_unk_8; // +0x8
    CMemoryStream *m_memoryStream; // +0x14
};
SIZE_IS(CEffectsManager, 0x18);
AT(CEffectsManager, m_unk_0, 0x0);
AT(CEffectsManager, m_memoryStream, 0x14);
