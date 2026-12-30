#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"

// size 0x5C
struct CBulletTime {
    ~CBulletTime(); // 0x619bc
    CBulletTime(); // 0x61a34
    float GetTimeFactor(); // 0x6182e
    int GetMaximumCharge(); // 0x6183a
    int GetCurrentCharge(); // 0x61846
    int GetTimeDelta(); // 0x61852
    int GetPlayTime(); // 0x6185e
    bool IsActive(); // 0x6186a
    void AddCharge(int); // 0x61886
    void Reset(); // 0x618ae
    void SaveLoad(CMemoryStream *); // 0x61904
    void SaveSave(CMemoryStream *); // 0x61968
    bool SFXThatForbidsBulletTimeSFXIsPlaying() const; // 0x61bb2
    void Activate(bool); // 0x61c90
    void Deactivate(); // 0x61dea
    void SetEnabled(bool); // 0x61f20
    void Update(float); // 0x61f4a

    static CBulletTime *Singleton; // 0x51672c
    static CBulletTime *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 16, SOURCE_ROOT "../../src/Game/Gameplay/BulletTime.h");
        return Singleton;
    }

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    FlashCharacter m_flashCharacter; // +0x8
    int m_maximumCharge; // +0x30
    int m_currentCharge; // +0x34
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_timeDelta; // +0x40
    int m_playTime; // +0x44
    float m_timeFactor; // +0x48
    float m_unk_4C; // +0x4C
    bool m_unk_50; // +0x50
    bool m_unk_51; // +0x51
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
};
SIZE_IS(CBulletTime, 0x5C);
AT(CBulletTime, m_unk_0, 0x0);
AT(CBulletTime, m_timeDelta, 0x40);
AT(CBulletTime, m_unk_58, 0x58);
