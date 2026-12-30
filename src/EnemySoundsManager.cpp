#include "game/EnemySoundsManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <stdio.h>
#include "functions.h"
#include "globals.h"

int getRand(int, int);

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

int EnemySoundsManager::GetRandomHelpSoundIndex(int enemyType)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_48;
    if (sounds.empty())
        return -1;

    int ret0, tmp0 = getRand(0, static_cast<int>(sounds.size()) - 1);
    ret0 = tmp0;
    return ret0;
}

void EnemySoundsManager::Update(int value)
{
    m_unk_724 = m_unk_724 + value;
    m_unk_72C = m_unk_72C + value;
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (m_unk_738 <= -1) {
        return;
    }
    char *text = const_cast<char *>(m_unk_0[m_unk_734].m_unk_3C[m_unk_730].c_str());
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager *voxSoundManager2 = *voxSoundManager;
    if (voxSoundManager2->IsPlaying(text)) {
        return;
    }
    char *text2 = const_cast<char *>(m_unk_0[m_unk_73C].m_unk_24[m_unk_738].c_str());
    if (!*voxSoundManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->Play(text2, m_unk_740, 0, 0);
    m_unk_738 = -1;
    m_unk_730 = -1;
}
