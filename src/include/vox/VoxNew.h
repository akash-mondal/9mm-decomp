#pragma once
#include "std.h"
#include "fwd.h"
#include "vox/SAllocator.h"

namespace vox {
struct _VoxNewTag {};
}

// new ((vox::VoxMemHint)0, vox::_VoxNewTag()) T: an object in the memory of the sound engine; it ends with its destructor and VoxFree.
inline void *operator new(size_t size, vox::VoxMemHint hint, vox::_VoxNewTag)
{
    return VoxAlloc(size, hint);
}
