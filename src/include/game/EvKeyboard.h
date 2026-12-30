#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x14; id 0
struct EvKeyboard : IEvent {
    EvKeyboard() {}
    EvKeyboard(int key, bool pressed) : IEvent(0), m_char(0), m_pressed(pressed), m_isShift(false), m_isControl(false), m_unk_13(false)
    {
        // left and right modifier keys count as the same key
        if (key == 0xA0 || key == 0xA1)
            m_keycode = 0x10;
        else if (key == 0xA2 || key == 0xA3)
            m_keycode = 0x11;
        else if (key == 0xA4 || key == 0xA5)
            m_keycode = 0x12;
        else if (key == 3)
            m_keycode = 0xD;
        else
            m_keycode = key;
    }
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x45c20

    int m_char; // +0x8
    int m_keycode; // +0xC
    bool m_pressed; // +0x10
    bool m_isShift; // +0x11
    bool m_isControl; // +0x12
    bool m_unk_13; // +0x13
};
SIZE_IS(EvKeyboard, 0x14);
AT(EvKeyboard, m_unk_13, 0x13);
