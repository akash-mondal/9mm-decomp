#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x5C (never allocated alone)
struct TTarget {
    HEADER_INLINE TTarget(); // 0x102a0

    CGameObject *m_unk_0; // +0x0
    float m_unk_4; // +0x4
    CGameObject *m_unk_8; // +0x8
    CGameObject *m_unk_C; // +0xC
    CGameObject *m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    CGameObject *m_unk_2C; // +0x2C
    CGameObject *m_unk_30; // +0x30
    CGameObject *m_unk_34; // +0x34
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
