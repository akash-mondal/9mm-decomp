#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

extern int g_ScreenW;
extern int g_ScreenH;

// size about 0x5C (never allocated alone)
struct TTarget {
    HEADER_INLINE TTarget() // 0x102a0
    {
        m_unk_4C = g_ScreenW / 2;
        m_unk_50 = g_ScreenH / 2;
        m_unk_54 = 0;
        Reset();
    }
    TTarget &operator=(const TTarget &other)
    {
        m_unk_0 = other.m_unk_0;
        m_unk_4 = other.m_unk_4;
        m_unk_8 = other.m_unk_8;
        m_unk_14 = other.m_unk_14;
        m_unk_20 = other.m_unk_20;
        m_unk_2C = other.m_unk_2C;
        m_unk_40 = other.m_unk_40;
        m_unk_38 = other.m_unk_38;
        m_unk_3C = other.m_unk_3C;
        m_collisionBody = other.m_collisionBody;
        m_unk_44 = other.m_unk_44;
        m_unk_48 = other.m_unk_48;
        m_unk_4C = other.m_unk_4C;
        m_unk_50 = other.m_unk_50;
        m_unk_54 = other.m_unk_54;
        return *this;
    }
    void Reset()
    {
        m_unk_0 = NULL;
        m_unk_4 = 3.4028235e+38f;
        m_unk_8.set(0.0f, 0.0f, 0.0f);
        m_unk_14.set(0.0f, 0.0f, 0.0f);
        m_unk_38 = 1.0f;
        m_unk_3C = 1.0f;
        m_unk_44 = -1.0f;
        m_unk_48 = 0;
        m_collisionBody = NULL;
    }

    CGameObject *m_unk_0; // +0x0
    float m_unk_4; // +0x4
    glitch::core::vector3df m_unk_8; // +0x8
    glitch::core::vector3df m_unk_14; // +0x14
    glitch::core::vector3df m_unk_20; // +0x20
    glitch::core::vector3df m_unk_2C; // +0x2C
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    float m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    CCollisionBody *m_collisionBody; // +0x58
};
SIZE_IS(TTarget, 0x5C); // estimated
AT(TTarget, m_unk_0, 0x0);
AT(TTarget, m_unk_2C, 0x2C);
AT(TTarget, m_collisionBody, 0x58);
