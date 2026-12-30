#include "game/EnemySoundsManager.h"
#include "game/VoxSoundManager.h"

extern int getRand(int min, int max);

static VoxSoundManager *GetSoundManager()
{
    if (VoxSoundManager::Singleton == NULL) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    return VoxSoundManager::Singleton;
}

void EnemySoundsManager::PlayKillSound(int enemyType, glitch::core::vector3df position, int entityId)
{
    if (m_unk_0[enemyType].m_unk_24.empty()) {
        return;
    }

    if (m_unk_754 == entityId) {
        const char *currentTalk = m_unk_0[m_unk_750].m_unk_18[m_unk_74C].c_str();
        if (GetSoundManager()->IsPlaying(currentTalk)) {
            return;
        }
    }

    int index = getRand(0, static_cast<int>(m_unk_0[enemyType].m_unk_24.size()) - 1);
    if (m_unk_730 >= 0) {
        m_unk_738 = index;
        m_unk_73C = enemyType;
        m_unk_740 = position;
        return;
    }

    const char *soundName = m_unk_0[enemyType].m_unk_24[index].c_str();
    GetSoundManager()->Play(soundName, position, 0, false);
}
