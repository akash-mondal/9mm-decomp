#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size 0x1C
struct SStreamItrLoader {
    HEADER_INLINE ~SStreamItrLoader(); // 0x3b2232
    HEADER_INLINE void loadAndAdvance(glitch::io::IReadFile *, bool); // 0x3b1b22
    HEADER_INLINE glitch::io::SStreamItrLoader &operator=(const glitch::io::SStreamItrLoader &); // 0x3b2294

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x8
    bool m_unk_C; // +0xC
    int m_unk_10; // +0x10
    unsigned short m_unk_14; // +0x14
    unsigned short m_unk_16; // +0x16
    unsigned short m_unk_18; // +0x18
};
}}
SIZE_IS(glitch::io::SStreamItrLoader, 0x1C);
AT(glitch::io::SStreamItrLoader, m_unk_0, 0x0);
AT(glitch::io::SStreamItrLoader, m_unk_10, 0x10);
AT(glitch::io::SStreamItrLoader, m_unk_18, 0x18);
