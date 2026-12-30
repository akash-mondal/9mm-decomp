#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x14; id 0
struct EvKeyboard : IEvent {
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
