#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"

namespace gameswf {
// size about 0x14 (never allocated alone)
struct button_action {
    ~button_action(); // 0x3f0fd4
    void read(gameswf::stream *, int); // 0x3f0f5a

    int m_unk_0; // +0x0
    gameswf::array<gameswf::action_buffer *> m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::button_action, 0x14); // estimated
AT(gameswf::button_action, m_unk_0, 0x0);
AT(gameswf::button_action, m_unk_4, 0x4);
