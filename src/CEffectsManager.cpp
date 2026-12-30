#include "glitch/ps/PSConstants.h"
#include "game/CEffectsManager.h"
#include "game/CMemoryStream.h"

CEffectsManager *CEffectsManager::Singleton;

CEffectsManager::CEffectsManager()
{
    if (Singleton != NULL)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x16, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/EffectsManager.cpp");
    Singleton = this;
    m_memoryStream = NULL;
    m_unk_4 = NULL;
}

CMemoryStream *CEffectsManager::GetEffectStream(const char *effectName)
{
    const int count = m_unk_0;

    for (int index = 0; index != count; ++index) {
        char *name = m_unk_8[index];
        if (strcmp(effectName, name) == 0) {
            const int position = m_unk_4[index];
            CMemoryStream *stream = m_memoryStream;
            if (position > stream->m_unk_8)
                printf("assert %s failed(%d) %s\n", "pos <= m_length", 0x19, "../../src/IO/Memory/MemoryStream.h");
            stream->m_unk_C = position;
            return m_memoryStream;
        }
    }

    return NULL;
}
