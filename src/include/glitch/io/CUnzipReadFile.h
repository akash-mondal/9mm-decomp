#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CReadFile.h"

namespace glitch { namespace io {
// size 0x20
struct CUnzipReadFile : glitch::io::CReadFile {
    virtual ~CUnzipReadFile(); // slot +0x00 0x3330ba
    virtual char *getFileName() const; // slot +0x28 0x332626

    CUnzipReadFile(const glitch::core::stringc &, const char *); // 0x332ac8

    glitch::core::stringc m_fileName; // +0x1C
};
}}
SIZE_IS(glitch::io::CUnzipReadFile, 0x20);
AT(glitch::io::CUnzipReadFile, m_fileName, 0x1C);
