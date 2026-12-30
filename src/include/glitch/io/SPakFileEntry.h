#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/isLess.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size about 0x14 (never allocated alone)
struct SPakFileEntry {
    HEADER_IMPLICIT(SPakFileEntry() {})
    HEADER_IMPLICIT(HEADER_INLINE SPakFileEntry(const glitch::io::SPakFileEntry &);) // 0x32b90c
    HEADER_IMPLICIT(HEADER_INLINE ~SPakFileEntry();) // 0x32b962
    HEADER_IMPLICIT(HEADER_INLINE glitch::io::SPakFileEntry &operator=(const glitch::io::SPakFileEntry &);) // 0x32b878

    bool operator<(const SPakFileEntry &other) const { return glitch::core::isLess(m_unk_4, other.m_unk_4); }

    glitch::core::stringc m_unk_0; // +0x0
    glitch::core::stringc m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
}}
SIZE_IS(glitch::io::SPakFileEntry, 0x14); // estimated
AT(glitch::io::SPakFileEntry, m_unk_0, 0x0);
AT(glitch::io::SPakFileEntry, m_unk_8, 0x8);
AT(glitch::io::SPakFileEntry, m_unk_10, 0x10);
