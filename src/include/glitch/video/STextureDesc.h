#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x20 (never allocated alone)
struct STextureDesc {
    FORCE_INLINE STextureDesc()
        : m_unk_0(0), m_unk_4(EPF_A8_R8_G8_B8), m_unk_8(0), m_unk_C(0), m_unk_10(1), m_unk_14(1), m_unk_18(1), m_unk_1C(false), m_unk_1D(false), m_unk_1E(false)
    {
    }

    int m_unk_0; // +0x0
    glitch::video::E_PIXEL_FORMAT m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    unsigned int m_unk_10; // +0x10
    unsigned int m_unk_14; // +0x14
    unsigned int m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    bool m_unk_1D; // +0x1D
    bool m_unk_1E; // +0x1E
    char pad_1F[1]; // +0x1F
};
}}
SIZE_IS(glitch::video::STextureDesc, 0x20); // estimated
AT(glitch::video::STextureDesc, m_unk_0, 0x0);
AT(glitch::video::STextureDesc, m_unk_14, 0x14);
AT(glitch::video::STextureDesc, m_unk_1E, 0x1E);
