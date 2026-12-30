#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace res {
// size about 0x40 (never allocated alone)
struct File {
    HEADER_INLINE File(void *, unsigned int *, void **, bool, void *, void *); // 0x2e8e72
    HEADER_INLINE glitch::res::File &operator=(const glitch::res::File &); // 0x2e9170
    HEADER_INLINE int Init(void *); // 0x2e91e8
    int Init(); // 0x39ab54
    int Init(glitch::res::FileReader *); // 0x39b01a

    static int SizeOfHeader; // 0x51ce5c
    static unsigned char ExternalFilePtr[8]; // 0x51ce60
    static int ExtractStringTable; // 0x51ce78
    static unsigned char ExternalFileOffsetTableSize[8]; // 0x51ce68
    static unsigned char ExternalFileStringTableSize[8]; // 0x51ce70

    void *m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    void *m_unk_8; // +0x8
    void *m_unk_C; // +0xC
    int m_unk_10; // +0x10
    std::vector<glitch::core::SSharedString> m_unk_14; // +0x14
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    unsigned long m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    glitch::core::stringw *m_unk_30; // +0x30
    glitch::core::stringw *m_unk_34; // +0x34
    bool m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
};
}}
SIZE_IS(glitch::res::File, 0x40); // estimated
AT(glitch::res::File, m_unk_0, 0x0);
AT(glitch::res::File, m_unk_24, 0x24);
AT(glitch::res::File, m_unk_3C, 0x3C);
