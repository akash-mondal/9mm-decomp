#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x8 (never allocated alone)
struct event_id {
    const gameswf::tu_stringi *get_function_name() const; // 0x3e7002

    unsigned char m_unk_0; // +0x0
    char m_unk_1; // +0x1
    int m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::event_id, 0x8); // estimated
AT(gameswf::event_id, m_unk_0, 0x0);
AT(gameswf::event_id, m_unk_4, 0x4);
