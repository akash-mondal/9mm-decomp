#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/res/FileReader.h"

namespace glitch { namespace collada {
// size about 0x8 (never allocated alone)
struct CResFileReader : glitch::res::FileReader {
    HEADER_IMPLICIT(virtual ~CResFileReader();) // slot +0x00 0x2e8e1e
    virtual int tell(); // slot +0x08 0x2e74a0
    virtual int read(void *, unsigned int); // slot +0x0C 0x2e74b4
    virtual int seek(long, bool); // slot +0x10 0x2e74c8
    virtual int getSize(); // slot +0x14 0x2e74f0

    explicit CResFileReader(glitch::io::IReadFile *readFile) : m_unk_4(readFile) {}

    glitch::io::IReadFile *m_unk_4; // +0x4
};
}}
SIZE_IS(glitch::collada::CResFileReader, 0x8); // estimated
AT(glitch::collada::CResFileReader, m_unk_4, 0x4);
