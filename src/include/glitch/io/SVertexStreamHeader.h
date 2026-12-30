#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size 0xC
struct SVertexStreamHeader {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::io::SVertexStreamHeader, 0xC);
AT(glitch::io::SVertexStreamHeader, m_unk_0, 0x0);
AT(glitch::io::SVertexStreamHeader, m_unk_8, 0x8);
