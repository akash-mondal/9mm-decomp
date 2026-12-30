#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size about 0x30 (never allocated alone)
struct CDamage {
    CDamage() {}
    CDamage(float amount)
        : m_unk_0(amount), m_unk_4(0), m_unk_8(-1), m_unk_C(0), m_unk_10(0.0f, 0.0f, 0.0f), m_unk_1C(0), m_unk_20(-1), m_unk_24(1),
          m_gameObject(0), m_unk_2C(false), m_unk_2D(false), m_unk_2E(false)
    {
    }

    CDamage(float amount, int type, int weapon, int unk, const glitch::core::vector3df &direction, int source)
        : m_unk_0(amount), m_unk_4(type), m_unk_8(weapon), m_unk_C(unk), m_unk_10(direction), m_unk_1C(source), m_unk_20(-1), m_unk_24(1),
          m_gameObject(0), m_unk_2C(false), m_unk_2D(false), m_unk_2E(false)
    {
    }

    float m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    glitch::core::vector3df m_unk_10; // +0x10
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    CGameObject *m_gameObject; // +0x28
    bool m_unk_2C; // +0x2C
    bool m_unk_2D; // +0x2D
    bool m_unk_2E; // +0x2E
    char pad_2F[1]; // +0x2F
};
SIZE_IS(CDamage, 0x30); // estimated
AT(CDamage, m_unk_0, 0x0);
AT(CDamage, m_unk_C, 0xC);
AT(CDamage, m_unk_2D, 0x2D);
