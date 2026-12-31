#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0xC (never allocated alone)
struct SImage {

    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    const char *m_unk_8; // +0x8
    int m_unk_C; // +0xC
    boost::intrusive_ptr<glitch::video::ITexture> m_texture; // +0x10
};
}}
