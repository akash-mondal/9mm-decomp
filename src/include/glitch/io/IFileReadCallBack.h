#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
// size about 0x4 (never allocated alone)
struct IFileReadCallBack {
    virtual ~IFileReadCallBack() {} // slot +0x00
    virtual int read(void *, int) = 0; // slot +0x08
    virtual long getSize() const = 0; // slot +0x0C
};
}}
SIZE_IS(glitch::io::IFileReadCallBack, 0x4); // estimated
