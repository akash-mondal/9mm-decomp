#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0xC; id 1
struct EvMouseMove : IEvent {
    EvMouseMove() {}
    EvMouseMove(short x, short y) : IEvent(1), m_x(x), m_y(y) {}
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x1b9efe

    short m_x; // +0x8
    short m_y; // +0xA
};
SIZE_IS(EvMouseMove, 0xC);
AT(EvMouseMove, m_y, 0xA);
