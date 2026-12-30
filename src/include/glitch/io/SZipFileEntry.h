#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size about 0x30 (never allocated alone)
struct SZipFileEntry {
    HEADER_INLINE SZipFileEntry(const glitch::io::SZipFileEntry &); // 0x332c18
    HEADER_IMPLICIT(HEADER_INLINE ~SZipFileEntry();) // 0x332c96
    HEADER_INLINE glitch::io::SZipFileEntry &operator=(const glitch::io::SZipFileEntry &); // 0x332b58

    bool operator<(const SZipFileEntry &other) const { return m_unk_4 < other.m_unk_4; }

    glitch::core::stringc m_unk_0; // +0x0
    glitch::core::stringc m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    unsigned short m_unk_2C; // +0x2C
    char pad_2E[2]; // +0x2E
};
}}
SIZE_IS(glitch::io::SZipFileEntry, 0x30); // estimated
AT(glitch::io::SZipFileEntry, m_unk_0, 0x0);
AT(glitch::io::SZipFileEntry, m_unk_18, 0x18);
AT(glitch::io::SZipFileEntry, m_unk_2C, 0x2C);
