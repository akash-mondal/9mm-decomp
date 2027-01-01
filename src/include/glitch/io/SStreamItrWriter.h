#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size 0x1C
struct SStreamItrWriter {
    FORCE_INLINE SStreamItrWriter &operator=(const SStreamItrWriter &other)
    {
        m_unk_0[0] = other.m_unk_0[0];
        m_unk_0[1] = other.m_unk_0[1];
        m_unk_10 = other.m_unk_10;
        m_unk_14 = other.m_unk_14;
        m_unk_16 = other.m_unk_16;
        m_unk_18 = other.m_unk_18;
        return *this;
    }

    HEADER_INLINE void writeAndAdvance(glitch::io::IWriteFile *, bool); // 0x3b199e

    long long m_unk_0[2]; // +0x0, one value in the byte order of the file
    const unsigned char *m_unk_10; // +0x10, the next element
    unsigned short m_unk_14; // +0x14, the number of values
    unsigned short m_unk_16; // +0x16, the size of a value
    unsigned short m_unk_18; // +0x18, the stride
};
}}
SIZE_IS(glitch::io::SStreamItrWriter, 0x1C);
AT(glitch::io::SStreamItrWriter, m_unk_0, 0x0);
AT(glitch::io::SStreamItrWriter, m_unk_10, 0x10);
AT(glitch::io::SStreamItrWriter, m_unk_18, 0x18);
