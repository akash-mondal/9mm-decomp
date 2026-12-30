#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size about 0x34 (never allocated alone)
struct CTemplateNavMesh : IComponentBase {
    virtual ~CTemplateNavMesh(); // slot +0x00 0x1002e2

    char pad_4[48]; // +0x4
};
SIZE_IS(CTemplateNavMesh, 0x34); // estimated
