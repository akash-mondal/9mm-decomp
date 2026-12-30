#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size not seen, from gameswf::smart_ptr<gameswf::traits_info>
template<typename T0> struct smart_ptr {
    void set_ref(T0 *); // 0x3e6d6a

    T0 *m_traits_info; // +0x0
};
}
