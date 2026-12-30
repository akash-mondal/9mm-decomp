#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size 0x1
struct IObject {
    IObject(); // 0x33312e
    ~IObject(); // 0x333134
};
}
SIZE_IS(glitch::IObject, 0x1);
