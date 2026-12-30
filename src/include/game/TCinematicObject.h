#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x3C (never allocated alone)
struct TCinematicObject {

    CGameObject *m_gameObject; // +0x0
    char pad_4[4]; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    std::vector<TScriptEvent> m_unk_30; // +0x30
};
SIZE_IS(TCinematicObject, 0x3C); // estimated
AT(TCinematicObject, m_gameObject, 0x0);
AT(TCinematicObject, m_unk_1C, 0x1C);
AT(TCinematicObject, m_unk_30, 0x30);
