#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x8. Only the id: the payload is in the subclasses. A receiver looks at the id and casts, for example
//   if (event->m_unk_4 == EVENT_KEYBOARD) { const EvKeyboard *key = static_cast<const EvKeyboard *>(event); ... key->m_keycode ... }
enum EEventId {
    EVENT_KEYBOARD = 0,          // EvKeyboard
    EVENT_MOUSE_MOVE = 1,        // EvMouseMove
    EVENT_MOUSE_BUTTON = 2,      // EvMouseButton
    EVENT_MOUSE_WHEEL = 3,       // EvMouseWheel
    EVENT_JOYSTICK = 4,          // EvJoystick
    EVENT_TOUCH_PRESS = 5,       // EvTouchScreenPress
    EVENT_TOUCH_MOVE = 6,        // EvTouchScreenMove
    EVENT_PAD_STICK_MOVE = 0xB,  // EvStickMove
    EVENT_STICK_MOVE = 0xD,      // EvStickMove
    EVENT_STICK_RELEASED = 0xE,  // EvStickReleased
    EVENT_ACCELERATION = 0x10,   // EvAcceleration
    EVENT_SLOW_MOTION = 0x1B,    // EvSlowMotion
    EVENT_BULLET_TRAVEL = 0x1C,  // EvBulletTravel
    EVENT_BULLET_HIT = 0x1D,     // EvBulletHit
    EVENT_MAKE_NOISE = 0x24      // EvMakeNoise
};
struct IEvent {
    IEvent() {}
    IEvent(unsigned int id) : m_unk_4(id) {}
    virtual int GetSize() const = 0; // slot +0x00

    unsigned int m_unk_4; // +0x4, the id
};
SIZE_IS(IEvent, 0x8);
AT(IEvent, m_unk_4, 0x4);
