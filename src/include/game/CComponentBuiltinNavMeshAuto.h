#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size about 0x4 (never allocated alone)
struct CComponentBuiltinNavMeshAuto : IComponentBase {
    HEADER_INLINE virtual ~CComponentBuiltinNavMeshAuto() HEADER_EMPTY_BODY // slot +0x00 0xf6f68
};
SIZE_IS(CComponentBuiltinNavMeshAuto, 0x4); // estimated
