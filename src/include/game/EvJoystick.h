#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x10; id 4; which button or axis, and its value
struct EvJoystick : IEvent {
    EvJoystick() {}
    EvJoystick(int control, float value) : IEvent(4), m_control(control), m_value(value) {}
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x1b9f1c

    static int s_currentAxis; // 0x518c14
    static bool s_sendOnlyAxis; // 0x518c10

    int m_control; // +0x8
    float m_value; // +0xC
};
SIZE_IS(EvJoystick, 0x10);
AT(EvJoystick, m_value, 0xC);
