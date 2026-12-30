#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/quaternion.h"

// size about 0x3C (never allocated alone)
struct TCinematicObject {

    CGameObject *m_gameObject; // +0x0
    bool m_unk_4; // +0x4
    char pad_5[3]; // +0x5
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    glitch::core::quaternion m_unk_20; // +0x20
    std::vector<TScriptEvent> m_unk_30; // +0x30
};
SIZE_IS(TCinematicObject, 0x3C); // estimated
AT(TCinematicObject, m_gameObject, 0x0);
AT(TCinematicObject, m_unk_1C, 0x1C);
AT(TCinematicObject, m_unk_30, 0x30);
