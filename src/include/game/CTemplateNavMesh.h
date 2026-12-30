#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CComponentBase.h"
#include "game/CComponentBuiltinNavMesh.h"

// size about 0x34 (never allocated alone)
struct CTemplateNavMesh : CComponentBase, CComponentBuiltinNavMesh {
    HEADER_INLINE virtual ~CTemplateNavMesh() HEADER_EMPTY_BODY // slot +0x00 0x1002e2
};
SIZE_IS(CTemplateNavMesh, 0x34); // estimated
