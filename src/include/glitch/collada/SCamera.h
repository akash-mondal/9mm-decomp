#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x1C (never allocated alone)
struct SCamera {

    const char *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    const char *m_unk_18; // +0x18, the node to look at
};
}}
SIZE_IS(glitch::collada::SCamera, 0x1C); // estimated
AT(glitch::collada::SCamera, m_unk_0, 0x0);
AT(glitch::collada::SCamera, m_unk_C, 0xC);
AT(glitch::collada::SCamera, m_unk_18, 0x18);
