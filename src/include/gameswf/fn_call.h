#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x18 (never allocated alone)
struct fn_call {
    HEADER_INLINE gameswf::root *get_root() const; // 0x3d9a24

    const gameswf::as_value &arg(int n) const { return m_unk_8[m_unk_14 - n]; }

    gameswf::as_value *m_unk_0; // +0x0
    gameswf::as_object *m_as_object; // +0x4
    gameswf::as_value *m_unk_8; // +0x8
    gameswf::as_environment *m_as_environment; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
}
SIZE_IS(gameswf::fn_call, 0x18); // estimated
AT(gameswf::fn_call, m_unk_0, 0x0);
AT(gameswf::fn_call, m_as_environment, 0xC);
AT(gameswf::fn_call, m_unk_14, 0x14);
