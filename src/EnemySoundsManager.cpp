#include "game/EnemySoundsManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <stdio.h>

int getRand(int, int);

int EnemySoundsManager::GetRandomHelpSoundIndex(int enemyType)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_48;
    if (sounds.empty())
        return -1;

    return getRand(0, static_cast<int>(sounds.size()) - 1);
}

void EnemySoundsManager::Update(int elapsed)
{
    m_unk_724 += elapsed;
    m_unk_72C += elapsed;

    if (m_unk_738 < 0)
        return;

    const char *currentSound = m_unk_0[m_unk_734].m_unk_3C[m_unk_730].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    if (VoxSoundManager::Singleton->IsPlaying(currentSound))
        return;

    const char *pendingSound = m_unk_0[m_unk_73C].m_unk_24[m_unk_738].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(pendingSound, m_unk_740, 0, false);

    m_unk_738 = -1;
    m_unk_730 = -1;
}

void EnemySoundsManager::StopCurrentTalkSound(int talkerId)
{
    if (m_unk_754 != talkerId)
        return;

    const char *sound = m_unk_0[m_unk_750].m_unk_18[m_unk_74C].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Stop(sound, 0);

    m_unk_754 = -1;
    m_unk_74C = -1;
    m_unk_750 = -1;
}

void EnemySoundsManager::PlayWeaponSound(int enemyType, glitch::core::vector3df position)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_54;
    if (sounds.empty())
        return;

    int soundIndex = getRand(0, static_cast<int>(sounds.size()) - 1);
    const char *sound = sounds[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void EnemySoundsManager::PlaySorrowSound(int enemyType, glitch::core::vector3df position)
{
    if (m_unk_0[enemyType].m_unk_3C.empty())
        return;

    int soundIndex = getRand(
        0, static_cast<int>(m_unk_0[enemyType].m_unk_3C.size()) - 1);
    m_unk_730 = soundIndex;
    m_unk_734 = enemyType;

    const char *sound = m_unk_0[enemyType].m_unk_3C[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void EnemySoundsManager::PlayHelpSound(int enemyType, int soundIndex,
                                       glitch::core::vector3df position)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_48;
    if (sounds.empty())
        return;
    if (m_unk_724 < m_unk_720)
        return;

    m_unk_724 = 0;
    const char *sound = sounds[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void EnemySoundsManager::PlaySupportSound(int enemyType, glitch::core::vector3df position)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_30;
    if (sounds.empty())
        return;
    if (m_unk_724 < m_unk_720)
        return;

    m_unk_724 = 0;
    int soundIndex = getRand(0, static_cast<int>(sounds.size()) - 1);
    const char *sound = sounds[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void EnemySoundsManager::PlayDieSound(int enemyType, glitch::core::vector3df position,
                                      CGameObject *object)
{
    if (m_unk_758 == object) {
        const char *stoppedSound = m_unk_764.c_str();
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->StopByHandleId(stoppedSound, m_unk_75C, 5);
    }

    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_C;
    if (sounds.empty())
        return;

    int soundIndex = getRand(0, static_cast<int>(sounds.size()) - 1);
    const char *sound = sounds[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void EnemySoundsManager::PlayHurtSound(int enemyType, glitch::core::vector3df position)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_0;
    if (sounds.empty())
        return;
    if (m_unk_72C < m_unk_728)
        return;

    m_unk_72C = 0;
    int soundIndex = getRand(0, static_cast<int>(sounds.size()) - 1);
    const char *sound = sounds[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

EnemySoundsManager::EnemySoundsManager()
    : m_unk_720(5000),
      m_unk_724(0),
      m_unk_728(1500),
      m_unk_72C(0),
      m_unk_730(-1),
      m_unk_734(-1),
      m_unk_738(-1),
      m_unk_73C(-1),
      m_unk_740(0.0f, 0.0f, 0.0f),
      m_unk_74C(-1),
      m_unk_750(-1),
      m_unk_754(-1),
      m_unk_758(0),
      m_unk_75C(-1)
{
    InitSounds();
}

EnemySoundsManager *EnemySoundsManager::GetInstance()
{
    if (!m_instance)
        m_instance = new EnemySoundsManager();

    return m_instance;
}
