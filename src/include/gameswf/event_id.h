#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"

namespace gameswf {
namespace key {
enum code {
    BACKSPACE = 8, TAB = 9, ENTER = 13,
    PGDN = 0x21, PGUP = 0x22, END = 0x23, HOME = 0x24,
    LEFT = 0x25, UP = 0x26, RIGHT = 0x27, DOWN = 0x28,
    INSERT = 0x2d, DELETEKEY = 0x2e
};
}

// size about 0x8 (never allocated alone)
struct event_id {
    enum id_code {
        INVALID, PRESS, RELEASE, RELEASE_OUTSIDE,
        ROLL_OVER, ROLL_OUT, DRAG_OVER, DRAG_OUT, KEY_PRESS,
        LOAD = 10, ENTER_FRAME = 12
    };

    const gameswf::tu_stringi *get_function_name() const; // 0x3e7002
    event_id() : m_unk_0(INVALID), m_unk_1(0), m_unk_2(0), m_unk_4(0) {}
    event_id(id_code id, unsigned char key = 0) : m_unk_0(id), m_unk_1(key), m_unk_2(0), m_unk_4(0) {}
    bool operator==(const event_id &other) const
    {
        return m_unk_0 == other.m_unk_0 && m_unk_1 == other.m_unk_1 && m_unk_4 == other.m_unk_4;
    }

    unsigned char m_unk_0; // +0x0
    unsigned char m_unk_1; // +0x1
    unsigned short m_unk_2; // +0x2
    const gameswf::array<gameswf::as_value> *m_unk_4; // +0x4 arguments of the handler
};
}
SIZE_IS(gameswf::event_id, 0x8); // estimated
AT(gameswf::event_id, m_unk_0, 0x0);
AT(gameswf::event_id, m_unk_4, 0x4);
