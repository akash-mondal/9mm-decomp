#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x2C (never allocated alone)
struct SBatchConfig {
    HEADER_INLINE ~SBatchConfig(); // 0x354f3e
    HEADER_INLINE glitch::scene::SBatchConfig &operator=(const glitch::scene::SBatchConfig &); // 0x354ec2

    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    char pad_24[4]; // +0x24
    glitch::IReferenceCounted *m_referenceCounted; // +0x28
};
}}
SIZE_IS(glitch::scene::SBatchConfig, 0x2C); // estimated
AT(glitch::scene::SBatchConfig, m_unk_0, 0x0);
AT(glitch::scene::SBatchConfig, m_unk_14, 0x14);
AT(glitch::scene::SBatchConfig, m_referenceCounted, 0x28);
