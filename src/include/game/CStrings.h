#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x28
struct CStrings {
    CStrings(); // 0x755c
    int LoadStringPack(glitch::io::IReadFile *, glitch::io::IReadFile *); // 0x7260
    int LoadVoicePack(glitch::io::IReadFile *, glitch::io::IReadFile *); // 0x73ec
    void FreeMemory(); // 0x759e
    int LoadStringMap(glitch::io::IReadFile *); // 0x762e
    int GetStringIdFromName(const char *); // 0x779c

    glitch::core::stringw *m_unk_0; // +0x0
    glitch::core::stringw *m_unk_4; // +0x4
    glitch::core::stringw *m_unk_8; // +0x8
    glitch::core::stringw *m_unk_C; // +0xC
    std::map<std::string, int> m_unk_10; // +0x10
};
SIZE_IS(CStrings, 0x28);
AT(CStrings, m_unk_0, 0x0);
AT(CStrings, m_unk_8, 0x8);
AT(CStrings, m_unk_10, 0x10);
