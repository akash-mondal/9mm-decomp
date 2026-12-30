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

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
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
    static void PlayWeaponSound(int, glitch::core::vector3df); // 0x1675d4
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

    char pad_0[12]; // +0x0
    std::vector<std::string> m_unk_C; // +0xC
    std::vector<std::string> m_unk_18; // +0x18
    std::vector<std::string> m_unk_24; // +0x24
    char pad_30[12]; // +0x30
    std::vector<std::string> m_unk_3C; // +0x3C
    char pad_48[24]; // +0x48
    std::vector<std::string> m_unk_60; // +0x60
    std::vector<std::string> m_unk_6C; // +0x6C
    std::vector<std::string> m_unk_78; // +0x78
    std::vector<std::string> m_unk_84; // +0x84
    char pad_90[12]; // +0x90
    std::vector<std::string> m_unk_9C; // +0x9C
    char pad_A8[24]; // +0xA8
    std::vector<std::string> m_unk_C0; // +0xC0
    std::vector<std::string> m_unk_CC; // +0xCC
    std::vector<std::string> m_unk_D8; // +0xD8
    std::vector<std::string> m_unk_E4; // +0xE4
    char pad_F0[12]; // +0xF0
    std::vector<std::string> m_unk_FC; // +0xFC
    char pad_108[24]; // +0x108
    std::vector<std::string> m_unk_120; // +0x120
    std::vector<std::string> m_unk_12C; // +0x12C
    std::vector<std::string> m_unk_138; // +0x138
    std::vector<std::string> m_unk_144; // +0x144
    char pad_150[12]; // +0x150
    std::vector<std::string> m_unk_15C; // +0x15C
    char pad_168[24]; // +0x168
    std::vector<std::string> m_unk_180; // +0x180
    std::vector<std::string> m_unk_18C; // +0x18C
    std::vector<std::string> m_unk_198; // +0x198
    std::vector<std::string> m_unk_1A4; // +0x1A4
    char pad_1B0[12]; // +0x1B0
    std::vector<std::string> m_unk_1BC; // +0x1BC
    char pad_1C8[24]; // +0x1C8
    std::vector<std::string> m_unk_1E0; // +0x1E0
    std::vector<std::string> m_unk_1EC; // +0x1EC
    std::vector<std::string> m_unk_1F8; // +0x1F8
    std::vector<std::string> m_unk_204; // +0x204
    char pad_210[12]; // +0x210
    std::vector<std::string> m_unk_21C; // +0x21C
    char pad_228[24]; // +0x228
    std::vector<std::string> m_unk_240; // +0x240
    std::vector<std::string> m_unk_24C; // +0x24C
    std::vector<std::string> m_unk_258; // +0x258
    char pad_264[84]; // +0x264
    std::vector<std::string> m_unk_2B8; // +0x2B8
    std::vector<std::string> m_unk_2C4; // +0x2C4
    char pad_2D0[24]; // +0x2D0
    std::vector<std::string> m_unk_2E8; // +0x2E8
    char pad_2F4[48]; // +0x2F4
    std::vector<std::string> m_unk_324; // +0x324
    char pad_330[24]; // +0x330
    std::vector<std::string> m_unk_348; // +0x348
    char pad_354[36]; // +0x354
    std::vector<std::string> m_unk_378; // +0x378
    char pad_384[84]; // +0x384
    std::vector<std::string> m_unk_3D8; // +0x3D8
    std::vector<std::string> m_unk_3E4; // +0x3E4
    std::vector<std::string> m_unk_3F0; // +0x3F0
    std::vector<std::string> m_unk_3FC; // +0x3FC
    std::vector<std::string> m_unk_408; // +0x408
    std::vector<std::string> m_unk_414; // +0x414
    char pad_420[24]; // +0x420
    std::vector<std::string> m_unk_438; // +0x438
    std::vector<std::string> m_unk_444; // +0x444
    std::vector<std::string> m_unk_450; // +0x450
    std::vector<std::string> m_unk_45C; // +0x45C
    char pad_468[12]; // +0x468
    std::vector<std::string> m_unk_474; // +0x474
    char pad_480[24]; // +0x480
    std::vector<std::string> m_unk_498; // +0x498
    std::vector<std::string> m_unk_4A4; // +0x4A4
    std::vector<std::string> m_unk_4B0; // +0x4B0
    char pad_4BC[12]; // +0x4BC
    std::vector<std::string> m_unk_4C8; // +0x4C8
    std::vector<std::string> m_unk_4D4; // +0x4D4
    char pad_4E0[60]; // +0x4E0
    std::vector<std::string> m_unk_51C; // +0x51C
    char pad_528[48]; // +0x528
    std::vector<std::string> m_unk_558; // +0x558
    std::vector<std::string> m_unk_564; // +0x564
    char pad_570[72]; // +0x570
    std::vector<std::string> m_unk_5B8; // +0x5B8
    char pad_5C4[84]; // +0x5C4
    std::vector<std::string> m_unk_618; // +0x618
    char pad_624[84]; // +0x624
    std::vector<std::string> m_unk_678; // +0x678
    char pad_684[156]; // +0x684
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
AT(EnemySoundsManager, m_unk_C, 0xC);
AT(EnemySoundsManager, m_unk_3D8, 0x3D8);
AT(EnemySoundsManager, m_unk_764, 0x764);
SIZE_IS(EnemySoundsManager::EnemySoundGroup, 0x60); // estimated
AT(EnemySoundsManager::EnemySoundGroup, m_unk_0, 0x0);
AT(EnemySoundsManager::EnemySoundGroup, m_unk_24, 0x24);
AT(EnemySoundsManager::EnemySoundGroup, m_unk_54, 0x54);
