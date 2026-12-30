#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x8
struct CComponentAIController : IComponentBase {
    HEADER_INLINE virtual ~CComponentAIController() HEADER_EMPTY_BODY // slot +0x00 0xf704e

    char pad_4[4]; // +0x4
};
SIZE_IS(CComponentAIController, 0x8);
