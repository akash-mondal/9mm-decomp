#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct TiXmlString {
    TiXmlString *assign(const char *, unsigned long); // 0x219410
    TiXmlString *append(const char *, unsigned long); // 0x2194f0

    static unsigned char npos[8]; // 0x47ed78
    static unsigned char nullrep_[12]; // 0x51a73c

    glitch::core::stringw *m_unk_0; // +0x0
};
SIZE_IS(TiXmlString, 0x4); // estimated
AT(TiXmlString, m_unk_0, 0x0);
