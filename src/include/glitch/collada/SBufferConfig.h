#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x8 (never allocated alone)
struct SBufferConfig {
    SBufferConfig() {}
    SBufferConfig(glitch::video::E_BUFFER_USAGE usage, bool unk4, bool unk5) : m_unk_0(usage), m_unk_4(unk4), m_unk_5(unk5) {}

    glitch::video::E_BUFFER_USAGE m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    bool m_unk_5; // +0x5
    char pad_6[2]; // +0x6
};
}}
SIZE_IS(glitch::collada::SBufferConfig, 0x8); // estimated
AT(glitch::collada::SBufferConfig, m_unk_0, 0x0);
AT(glitch::collada::SBufferConfig, m_unk_5, 0x5);
