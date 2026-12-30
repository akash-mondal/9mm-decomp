#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x10; ids 0xB (pad) and 0xD (stick on the screen)
struct EvStickMove : IEvent {
    EvStickMove() {}
    EvStickMove(float x, float y) : IEvent(0xD), m_x(x), m_y(y) {}
    EvStickMove(unsigned int id, float x, float y) : IEvent(id), m_x(x), m_y(y) {}
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x400d2

    float m_x; // +0x8
    float m_y; // +0xC
};
SIZE_IS(EvStickMove, 0x10);
AT(EvStickMove, m_y, 0xC);
