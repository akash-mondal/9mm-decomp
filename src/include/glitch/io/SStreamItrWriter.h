#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size 0x1C
struct SStreamItrWriter {
    HEADER_INLINE void writeAndAdvance(glitch::io::IWriteFile *, bool); // 0x3b199e

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    unsigned int m_unk_14; // +0x14
    unsigned short m_unk_18; // +0x18
};
}}
SIZE_IS(glitch::io::SStreamItrWriter, 0x1C);
AT(glitch::io::SStreamItrWriter, m_unk_0, 0x0);
AT(glitch::io::SStreamItrWriter, m_unk_C, 0xC);
AT(glitch::io::SStreamItrWriter, m_unk_18, 0x18);
