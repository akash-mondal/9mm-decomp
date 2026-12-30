#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x8 (never allocated alone)
struct smart_ptr_proxy {
    HEADER_INLINE void set_ref(gameswf::weak_proxy *) throw(); // 0x4f562

    gameswf::weak_proxy *m_weak_proxy; // +0x0
    gameswf::character *m_player; // +0x4
};
}
SIZE_IS(gameswf::smart_ptr_proxy, 0x8); // estimated
AT(gameswf::smart_ptr_proxy, m_weak_proxy, 0x0);
AT(gameswf::smart_ptr_proxy, m_player, 0x4);
