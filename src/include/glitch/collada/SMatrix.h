#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x64 (never allocated alone)
struct SMatrix {

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    char pad_C[4]; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    char pad_1C[4]; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    char pad_2C[4]; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    char pad_3C[36]; // +0x3C
    int m_unk_60; // +0x60
};
}}
SIZE_IS(glitch::collada::SMatrix, 0x64); // estimated
AT(glitch::collada::SMatrix, m_unk_0, 0x0);
AT(glitch::collada::SMatrix, m_unk_20, 0x20);
AT(glitch::collada::SMatrix, m_unk_60, 0x60);
