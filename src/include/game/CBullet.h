#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size about 0x58 (never allocated alone)
struct CBullet {
    virtual ~CBullet(); // slot +0x00 0x129610

    CBullet(); // 0x1295ae
    static void Launch(const glitch::core::vector3df &, const glitch::core::vector3df &, bool, float, glitch::core::vector3df, float, int, float); // 0x12961e
    bool UpdateBullet(int); // 0x129756

    glitch::core::vector3df m_unk_4; // +0x4
    glitch::core::vector3df m_unk_10; // +0x10
    glitch::core::vector3df m_unk_1C; // +0x1C
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    int m_unk_44; // +0x44
    bool m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    char pad_54[4]; // +0x54
};
SIZE_IS(CBullet, 0x58); // estimated
AT(CBullet, m_unk_4, 0x4);
AT(CBullet, m_unk_38, 0x38);
AT(CBullet, m_unk_50, 0x50);
