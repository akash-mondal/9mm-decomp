#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size 0x1C
struct SStreamItrLoader {
    explicit SStreamItrLoader(const boost::intrusive_ptr<glitch::video::IBuffer> &buffer) : m_buffer(buffer) {} // only inlined in the original
    HEADER_INLINE ~SStreamItrLoader(); // 0x3b2232
    HEADER_INLINE void loadAndAdvance(glitch::io::IReadFile *, bool); // 0x3b1b22
    HEADER_IMPLICIT(glitch::io::SStreamItrLoader &operator=(const glitch::io::SStreamItrLoader &);) // 0x3b2294

    union {
        unsigned short m_short;
        unsigned int m_int;
        unsigned long long m_long;
    } m_value; // +0x0, one value
    boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x8
    bool m_unk_C; // +0xC
    unsigned char *m_unk_10; // +0x10, the next element
    unsigned short m_unk_14; // +0x14, the number of values
    unsigned short m_unk_16; // +0x16, the size of a value
    unsigned short m_unk_18; // +0x18, the stride
};
}}
SIZE_IS(glitch::io::SStreamItrLoader, 0x1C);
AT(glitch::io::SStreamItrLoader, m_value, 0x0);
AT(glitch::io::SStreamItrLoader, m_unk_10, 0x10);
AT(glitch::io::SStreamItrLoader, m_unk_18, 0x18);
