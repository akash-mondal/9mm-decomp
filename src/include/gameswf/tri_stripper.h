#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x14 (never allocated alone)
struct tri_stripper {
    HEADER_INLINE void flush(gameswf::mesh_set *, int) const; // 0x41a2ca
    HEADER_INLINE void add_trapezoid(const gameswf::point &, const gameswf::point &, const gameswf::point &, const gameswf::point &); // 0x41a948

    const gameswf::array<gameswf::point> *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[8]; // +0x8
    int m_unk_10; // +0x10
};
}
SIZE_IS(gameswf::tri_stripper, 0x14); // estimated
AT(gameswf::tri_stripper, m_unk_0, 0x0);
AT(gameswf::tri_stripper, m_unk_10, 0x10);
