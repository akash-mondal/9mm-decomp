#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/index_box.h"

namespace gameswf {
// size 0x1C, from gameswf::grid_index_point<float, bool>
template<typename T0, typename T1> struct grid_index_point {
    HEADER_INLINE grid_index_point(gameswf::grid_index_autosize, const gameswf::index_box<T0> &, int, T0); // 0x3e3618
    ~grid_index_point();
    HEADER_INLINE int get_containing_cell_clamped(const gameswf::index_point<T0> &) const; // 0x3e1992
    HEADER_INLINE UnknownRet begin(const gameswf::index_box<T0> &); // 0x3e1dde
    HEADER_INLINE void add(const gameswf::index_point<T0> &, T1); // 0x3e27ce

    gameswf::index_box<T0> m_unk_0; // +0x0
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    unsigned char *m_unk_18; // +0x18
};
}
