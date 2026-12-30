#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size about 0x30 (never allocated alone)
struct CDamage {

    float m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    glitch::core::vector3df m_unk_10; // +0x10
    char pad_1C[12]; // +0x1C
    CGameObject *m_gameObject; // +0x28
    char pad_2C[1]; // +0x2C
    bool m_unk_2D; // +0x2D
    char pad_2E[2]; // +0x2E
};
SIZE_IS(CDamage, 0x30); // estimated
AT(CDamage, m_unk_0, 0x0);
AT(CDamage, m_unk_C, 0xC);
AT(CDamage, m_unk_2D, 0x2D);
