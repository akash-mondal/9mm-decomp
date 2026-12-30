#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IWriteFile.h"

namespace glitch { namespace io {
// size about 0x18 (never allocated alone)
struct CMemoryWriteFile : glitch::io::IWriteFile {
    HEADER_INLINE virtual ~CMemoryWriteFile(); // slot +0x00 0x338bb2
    virtual unsigned int write(const void *, unsigned int); // slot +0x0C 0x3afa94
    virtual void flush(); // slot +0x10 0x3af9d6
    virtual bool seek(long, bool); // slot +0x14 0x3afa16
    virtual long getPos() const; // slot +0x18 0x3af9dc
    virtual char *getFileName() const; // slot +0x1C 0x3af9e8
    virtual unsigned char getFullPath() const; // slot +0x20 0x3af9f2

    CMemoryWriteFile(unsigned long); // 0x3afb18
    unsigned char *getBuffer() const; // 0x3af9fc
    int getBufferSize() const; // 0x3afa08

    int m_pos; // +0x8
    std::vector<unsigned char, glitch::core::SAllocator<unsigned char> > m_data; // +0xC
};
}}
SIZE_IS(glitch::io::CMemoryWriteFile, 0x18); // estimated
