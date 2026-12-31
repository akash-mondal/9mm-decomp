#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x84
struct CCameraShaker {
    CCameraShaker() throw(); // 0x77878
    bool RecoilIsActive(); // 0x7790a
    void ResetCameraTranslation(); // 0x7791e
    void UpdateShake(int); // 0x7798c
    static CCameraShaker *GetInstance(); // 0x780da
    void ResetCameraRotation(); // 0x78112
    void Reset(); // 0x781a8
    void StartShaking(int, glitch::core::vector3df, glitch::core::vector3df, glitch::core::vector3df, glitch::core::vector3df); // 0x78236
    void StartRecoil(); // 0x78480
    void UpdateRecoil(int); // 0x78596
    void UpdateCamera(int); // 0x78666

    static CCameraShaker *m_instance; // 0x516828

    bool m_unk_0; // +0x0
    int m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    int m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    float m_unk_48; // +0x48
    bool m_unk_4C; // +0x4C
    bool m_unk_4D; // +0x4D
    bool m_unk_4E; // +0x4E
    float m_unk_50; // +0x50
    float m_unk_54; // +0x54
    float m_unk_58; // +0x58
    float m_unk_5C; // +0x5C
    float m_unk_60; // +0x60
    float m_unk_64; // +0x64
    float m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
    float m_unk_7C; // +0x7C
    bool m_unk_80; // +0x80
    bool m_unk_81; // +0x81
    bool m_unk_82; // +0x82
};
SIZE_IS(CCameraShaker, 0x84);
AT(CCameraShaker, m_unk_0, 0x0);
AT(CCameraShaker, m_unk_48, 0x48);
AT(CCameraShaker, m_unk_82, 0x82);
