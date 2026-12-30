#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x10; id 6
struct EvTouchScreenMove : IEvent {
    EvTouchScreenMove() {}
    EvTouchScreenMove(short x, short y, long touchId) : IEvent(6), m_x(x), m_y(y), m_touchId(touchId) {}
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x8214

    short m_x; // +0x8
    short m_y; // +0xA
    long m_touchId; // +0xC
};
SIZE_IS(EvTouchScreenMove, 0x10);
AT(EvTouchScreenMove, m_touchId, 0xC);
