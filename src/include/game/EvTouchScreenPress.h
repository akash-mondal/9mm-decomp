#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x14; id 5; pressed is false for released and cancelled touches
struct EvTouchScreenPress : IEvent {
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x820a

    short m_x; // +0x8
    short m_y; // +0xA
    long m_touchId; // +0xC
    bool m_isPressed; // +0x10
};
SIZE_IS(EvTouchScreenPress, 0x14);
AT(EvTouchScreenPress, m_isPressed, 0x10);
