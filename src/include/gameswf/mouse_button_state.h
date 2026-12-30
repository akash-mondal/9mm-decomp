#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x8 (never allocated alone)
struct mouse_button_state {
    HEADER_INLINE ~mouse_button_state(); // 0x417506

    gameswf::ref_counted *m_unk_0; // +0x0
    gameswf::ref_counted *m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::mouse_button_state, 0x8); // estimated
AT(gameswf::mouse_button_state, m_unk_0, 0x0);
AT(gameswf::mouse_button_state, m_unk_4, 0x4);
