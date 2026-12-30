#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x18
struct CEffectsManager {
    CEffectsManager(); // 0xe694c
    CMemoryStream *GetEffectStream(const char *); // 0xe68d8
    int Deserialize(const char *); // 0xe69da

    static CEffectsManager *Singleton; // 0x518c0c

    int m_unk_0; // +0x0
    glitch::core::stringw *m_unk_4; // +0x4
    std::vector<char *> m_unk_8; // +0x8
    CMemoryStream *m_memoryStream; // +0x14
};
SIZE_IS(CEffectsManager, 0x18);
AT(CEffectsManager, m_unk_0, 0x0);
AT(CEffectsManager, m_memoryStream, 0x14);
