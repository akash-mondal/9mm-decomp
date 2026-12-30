#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/SZIPFileHeader.h"

namespace glitch { namespace io {
// size about 0x30 (never allocated alone)
struct SZipFileEntry {
    HEADER_IMPLICIT(SZipFileEntry() {})
    HEADER_IMPLICIT(HEADER_INLINE SZipFileEntry(const glitch::io::SZipFileEntry &);) // 0x332c18
    HEADER_IMPLICIT(HEADER_INLINE ~SZipFileEntry();) // 0x332c96
    HEADER_IMPLICIT(HEADER_INLINE glitch::io::SZipFileEntry &operator=(const glitch::io::SZipFileEntry &);) // 0x332b58

    bool operator<(const SZipFileEntry &other) const { return m_unk_4 < other.m_unk_4; }

    glitch::core::stringc m_unk_0; // +0x0
    glitch::core::stringc m_unk_4; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
    int m_unk_C; // +0xC
    glitch::io::SZIPFileHeader m_unk_10; // +0x10
};
}}
SIZE_IS(glitch::io::SZipFileEntry, 0x30); // estimated
AT(glitch::io::SZipFileEntry, m_unk_0, 0x0);
AT(glitch::io::SZipFileEntry, m_unk_10, 0x10);
