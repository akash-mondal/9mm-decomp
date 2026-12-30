#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x10 (never allocated alone)
struct GroupXMLDef {
    HEADER_IMPLICIT(HEADER_INLINE GroupXMLDef(const vox::GroupXMLDef &);) // 0x1db084
    HEADER_INLINE GroupXMLDef(); // 0x1dc0d2
    HEADER_IMPLICIT(HEADER_INLINE ~GroupXMLDef();) // 0x1dca40
    HEADER_IMPLICIT(HEADER_INLINE vox::GroupXMLDef &operator=(const vox::GroupXMLDef &);) // 0x1db1b6

    int m_unk_0; // +0x0
    std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > m_unk_4; // +0x4
    std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
}
SIZE_IS(vox::GroupXMLDef, 0x10); // estimated
AT(vox::GroupXMLDef, m_unk_0, 0x0);
AT(vox::GroupXMLDef, m_unk_C, 0xC);
