#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/FileSystemInterface.h"

namespace vox {
// size 0x14
struct FileSystemStdio : vox::FileSystemInterface {
    virtual ~FileSystemStdio(); // slot +0x00 0x1ccee0
};
}
SIZE_IS(vox::FileSystemStdio, 0x14);
