#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen
struct CComponentFactory {
    static IComponent *CreateComponent(int, CGameObject *, void *); // 0x9419e
};
