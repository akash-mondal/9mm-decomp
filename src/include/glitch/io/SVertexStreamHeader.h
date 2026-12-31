#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size 0xC
struct SVertexStreamHeader {

    unsigned int m_unk_0; // +0x0, the offset in the vertex
    unsigned short m_unk_4; // +0x4, the attribute
    unsigned short m_unk_6; // +0x6, the type of the values
    unsigned short m_unk_8; // +0x8, the number of values
    unsigned short m_unk_A; // +0xA, the stride
};
}}
SIZE_IS(glitch::io::SVertexStreamHeader, 0xC);
AT(glitch::io::SVertexStreamHeader, m_unk_0, 0x0);
AT(glitch::io::SVertexStreamHeader, m_unk_8, 0x8);
