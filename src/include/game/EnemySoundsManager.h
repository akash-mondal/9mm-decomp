#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x768
struct EnemySoundsManager {
    struct EnemySoundGroup;
    // size about 0x60 (never allocated alone)
    struct EnemySoundGroup {
        EnemySoundGroup(); // 0x171498
        ~EnemySoundGroup(); // 0x171548

        std::vector<std::string> m_unk_0; // +0x0
        std::vector<std::string> m_unk_C; // +0xC
        std::vector<std::string> m_unk_18; // +0x18
        std::vector<std::string> m_unk_24; // +0x24
        std::vector<std::string> m_unk_30; // +0x30
        std::vector<std::string> m_unk_3C; // +0x3C
        std::vector<std::string> m_unk_48; // +0x48
        std::vector<std::string> m_unk_54; // +0x54
    };
    EnemySoundsManager(); // 0x171324
    int GetRandomHelpSoundIndex(int); // 0x1673e2
    void Update(int); // 0x16741a
    void StopCurrentTalkSound(int); // 0x16752e
    void PlayWeaponSound(int, glitch::core::vector3df); // 0x1675d4
    void PlaySorrowSound(int, glitch::core::vector3df); // 0x167674
    void PlayHelpSound(int, int, glitch::core::vector3df); // 0x167726
    void PlaySupportSound(int, glitch::core::vector3df); // 0x1677ce
    void PlayKillSound(int, glitch::core::vector3df, int); // 0x16789e
    void PlayTalkSound(int, glitch::core::vector3df, int, CGameObject *, bool); // 0x167a14
    void PlayDieSound(int, glitch::core::vector3df, CGameObject *); // 0x167b98
    void PlayHurtSound(int, glitch::core::vector3df); // 0x167cbc
    void InitSounds(); // 0x167d8a
    static EnemySoundsManager *GetInstance(); // 0x171446

    static EnemySoundsManager *m_instance; // 0x518e34

    EnemySoundGroup m_unk_0[19]; // +0x0, one for each kind of enemy
    int m_unk_720; // +0x720
    int m_unk_724; // +0x724
    int m_unk_728; // +0x728
    int m_unk_72C; // +0x72C
    int m_unk_730; // +0x730
    int m_unk_734; // +0x734
    int m_unk_738; // +0x738
    int m_unk_73C; // +0x73C
    glitch::core::vector3df m_unk_740; // +0x740
    int m_unk_74C; // +0x74C
    int m_unk_750; // +0x750
    CGameObject *m_unk_754; // +0x754
    CGameObject *m_unk_758; // +0x758
    int m_unk_75C; // +0x75C
    int m_unk_760; // +0x760
    std::string m_unk_764; // +0x764
};
SIZE_IS(EnemySoundsManager, 0x768);
AT(EnemySoundsManager, m_unk_720, 0x720);
AT(EnemySoundsManager, m_unk_764, 0x764);
SIZE_IS(EnemySoundsManager::EnemySoundGroup, 0x60); // estimated
AT(EnemySoundsManager::EnemySoundGroup, m_unk_0, 0x0);
AT(EnemySoundsManager::EnemySoundGroup, m_unk_24, 0x24);
AT(EnemySoundsManager::EnemySoundGroup, m_unk_54, 0x54);
