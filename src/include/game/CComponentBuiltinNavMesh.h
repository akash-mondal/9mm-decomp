#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size about 0x4 (never allocated alone)
struct CComponentBuiltinNavMesh : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinNavMesh() HEADER_EMPTY_BODY // slot +0x00 0xf6f96
};
SIZE_IS(CComponentBuiltinNavMesh, 0x4); // estimated
