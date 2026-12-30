#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ISharedObject.h"

namespace glitch { namespace io {
// size 0x14
struct CFile : glitch::ISharedObject<glitch::io::CFile> {
    CFile(__sFILE *, const char *, bool); // 0x3290aa
    ~CFile(); // 0x329228

    __sFILE *m___sFILE; // +0x4
    glitch::core::stringc m_unk_8; // +0x8
    char *m_unk_C; // +0xC, name without the path
    bool m_unk_10; // +0x10
};
}}
SIZE_IS(glitch::io::CFile, 0x14);
AT(glitch::io::CFile, m_unk_0, 0x0);
AT(glitch::io::CFile, m_unk_8, 0x8);
AT(glitch::io::CFile, m_unk_10, 0x10);
