#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size not seen, from gameswf::weak_ptr<gameswf::player>
template<typename T0> struct weak_ptr {
    void check_proxy() const; // 0x415892
    void operator=(T0 *); // 0x43518a
    operator gameswf::smart_ptr<T0>(); // 0x3fdaa4

    gameswf::weak_proxy *m_unk_0; // +0x0
    T0 *m_player; // +0x4
};
}
