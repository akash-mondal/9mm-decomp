#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x30
struct item {
    HEADER_IMPLICIT(HEADER_INLINE item();) // 0x1fc304
    HEADER_IMPLICIT(HEADER_INLINE item(const item &);) // 0x1fc590
    HEADER_IMPLICIT(HEADER_INLINE ~item();) // 0x20f48c
    void read(const slim::XmlNode *); // 0x1fbe16
    HEADER_IMPLICIT(HEADER_INLINE item &operator=(const item &);) // 0x1fc33e

    std::string m_unk_0; // +0x0
    std::string m_unk_4; // +0x4
    std::string m_unk_8; // +0x8
    std::string m_unk_C; // +0xC
    std::string m_unk_10; // +0x10
    std::string m_unk_14; // +0x14
    std::string m_unk_18; // +0x18
    std::string m_unk_1C; // +0x1C
    std::string m_unk_20; // +0x20
    std::string m_unk_24; // +0x24
    std::string m_unk_28; // +0x28
    std::string m_unk_2C; // +0x2C
};
SIZE_IS(item, 0x30);
AT(item, m_unk_0, 0x0);
AT(item, m_unk_18, 0x18);
AT(item, m_unk_2C, 0x2C);
