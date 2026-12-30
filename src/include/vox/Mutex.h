#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size 0x2C
struct Mutex {
    ~Mutex() throw(); // 0x1dcbe8
    Mutex(); // 0x1dcbf2
    void Unlock(); // 0x1dcbd4
    void Lock(); // 0x1dcbde

    char pad_0[44]; // +0x0
};
}
SIZE_IS(vox::Mutex, 0x2C);
