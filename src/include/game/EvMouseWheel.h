#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0xC; id 3
struct EvMouseWheel : IEvent {
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x1b9f12

    int m_delta; // +0x8
};
SIZE_IS(EvMouseWheel, 0xC);
AT(EvMouseWheel, m_delta, 0x8);
