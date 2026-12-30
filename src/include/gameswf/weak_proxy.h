#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x8 (never allocated alone)
struct weak_proxy {

    int m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    char pad_5[3]; // +0x5
};
}
SIZE_IS(gameswf::weak_proxy, 0x8); // estimated
AT(gameswf::weak_proxy, m_unk_0, 0x0);
AT(gameswf::weak_proxy, m_unk_4, 0x4);
