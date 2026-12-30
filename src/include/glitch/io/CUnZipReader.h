#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CZipReader.h"

namespace glitch { namespace io {
// size 0x34
struct CUnZipReader : glitch::io::CZipReader {
    HEADER_INLINE virtual ~CUnZipReader(); // slot +0x00 0x332e10
    virtual glitch::io::IReadFile *openFile(const char *); // slot +0x0C 0x332598

    CUnZipReader(glitch::io::IFileSystem *, const char *, bool, bool); // 0x3324bc
    int findFile(const char *); // 0x331b80

    glitch::io::IFileSystem *m_fileSystem; // +0x2C
    glitch::core::stringc m_unk_30; // +0x30
};
}}
SIZE_IS(glitch::io::CUnZipReader, 0x34);
AT(glitch::io::CUnZipReader, m_fileSystem, 0x2C);
AT(glitch::io::CUnZipReader, m_unk_30, 0x30);
