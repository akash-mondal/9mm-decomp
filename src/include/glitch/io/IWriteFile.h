#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0x14 (never allocated alone)
struct IWriteFile : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~IWriteFile(); // slot +0x00 0x2915e
    virtual unsigned int write(const void *, unsigned int) = 0; // slot +0x0C
    virtual void flush() = 0; // slot +0x10
    virtual bool seek(long, bool) = 0; // slot +0x14
    virtual long getPos() const = 0; // slot +0x18
    virtual const char *getFileName() const = 0; // slot +0x1C
    virtual unsigned char getFullPath() const = 0; // slot +0x20

    glitch::core::stringc m_pos; // +0x8
    char pad_C[8]; // +0xC
};
}}
SIZE_IS(glitch::io::IWriteFile, 0x14); // estimated
AT(glitch::io::IWriteFile, m_pos, 0x8);
