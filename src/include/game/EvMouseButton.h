#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x14; id 2; button 0 left, 1 and 2 the others
struct EvMouseButton : IEvent {
    EvMouseButton() {}
    EvMouseButton(int button, bool isPressed, short x, short y) : IEvent(2), m_button(button), m_isPressed(isPressed), m_x(x), m_y(y) {}
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x1b9f08

    int m_button; // +0x8
    bool m_isPressed; // +0xC
    short m_x; // +0xE
    short m_y; // +0x10
};
SIZE_IS(EvMouseButton, 0x14);
AT(EvMouseButton, m_y, 0x10);
