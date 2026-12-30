#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x30 (never allocated alone)
struct SZipFileEntry {
    SZipFileEntry() {}
    HEADER_INLINE SZipFileEntry(const vox::SZipFileEntry &); // 0x1ce174
    HEADER_INLINE ~SZipFileEntry(); // 0x1ce6b6
    HEADER_INLINE vox::SZipFileEntry &operator=(const vox::SZipFileEntry &); // 0x1ce0f4

    std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > m_unk_0; // +0x0
    std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > m_unk_4; // +0x4
    std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > m_unk_8; // +0x8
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
}
SIZE_IS(vox::SZipFileEntry, 0x30); // estimated
AT(vox::SZipFileEntry, m_unk_0, 0x0);
AT(vox::SZipFileEntry, m_unk_18, 0x18);
AT(vox::SZipFileEntry, m_unk_2C, 0x2C);
