#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size about 0x14 (never allocated alone)
struct BankXMLDef {
    BankXMLDef()
        : m_unk_0(0), m_unk_4(3), m_unk_8(0x7fffffff), m_unk_C(-0x7fffffff), m_unk_10("") {}

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > m_unk_10; // +0x10
};
}
SIZE_IS(vox::BankXMLDef, 0x14); // estimated
AT(vox::BankXMLDef, m_unk_0, 0x0);
AT(vox::BankXMLDef, m_unk_8, 0x8);
AT(vox::BankXMLDef, m_unk_10, 0x10);
