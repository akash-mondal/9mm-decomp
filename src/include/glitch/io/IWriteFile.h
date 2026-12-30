#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0x14 (never allocated alone)
struct IWriteFile : glitch::IReferenceCounted {
    HEADER_IMPLICIT(virtual ~IWriteFile();) // slot +0x00 0x2915e
    virtual unsigned int write(const void *, unsigned int) = 0; // slot +0x0C
    virtual void flush() = 0; // slot +0x10
    virtual bool seek(long, bool = false) = 0; // slot +0x14
    virtual long getPos() const = 0; // slot +0x18
    virtual const char *getFileName() const = 0; // slot +0x1C
    virtual const char *getFullPath() const = 0; // slot +0x20

};
}}
SIZE_IS(glitch::io::IWriteFile, 0x8); // estimated
