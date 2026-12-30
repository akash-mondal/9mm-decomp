#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/filter.h"

namespace gameswf {
// size about 0x14 (never allocated alone)
struct effect {

    static unsigned char identity[20]; // 0x599080

    int m_unk_0; // +0x0
    gameswf::array<gameswf::filter> m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::effect, 0x14); // estimated
AT(gameswf::effect, m_unk_0, 0x0);
AT(gameswf::effect, m_unk_4, 0x4);
