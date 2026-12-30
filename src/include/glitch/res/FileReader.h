#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace res {
// size about 0x4 (never allocated alone)
struct FileReader {
    virtual ~FileReader() {} // slot +0x00
    virtual int tell() = 0; // slot +0x08
    virtual int read(void *, unsigned int) = 0; // slot +0x0C
    virtual int seek(long, bool) = 0; // slot +0x10
    virtual int getSize() = 0; // slot +0x14
};
}}
SIZE_IS(glitch::res::FileReader, 0x4); // estimated
