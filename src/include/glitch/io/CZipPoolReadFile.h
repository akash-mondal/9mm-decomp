#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CLimitReadFile.h"

namespace glitch { namespace io {
// size 0x2C
struct CZipPoolReadFile : glitch::io::CLimitReadFile {
    HEADER_INLINE virtual ~CZipPoolReadFile(); // slot +0x00 0x33277e

    glitch::io::CZipReader *m_zipReader; // +0x24
    unsigned int m_unk_28; // +0x28
};
}}
SIZE_IS(glitch::io::CZipPoolReadFile, 0x2C);
AT(glitch::io::CZipPoolReadFile, m_zipReader, 0x24);
AT(glitch::io::CZipPoolReadFile, m_unk_28, 0x28);
