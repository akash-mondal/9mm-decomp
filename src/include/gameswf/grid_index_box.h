#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/index_box.h"

namespace gameswf {
// size about 0x20 (never allocated alone), from gameswf::grid_index_box<float, bool>
template<typename T0, typename T1> struct grid_index_box {
    struct iterator;
    // size about 0x34 (never allocated alone), from gameswf::grid_index_box<float, bool>::iterator
    struct iterator {
        HEADER_INLINE void advance(); // 0x3e3a76

        int m_unk_0; // +0x0
        char pad_4[16]; // +0x4
        int m_unk_14; // +0x14
        char pad_18[4]; // +0x18
        int m_unk_1C; // +0x1C
        int m_unk_20; // +0x20
        int m_unk_24; // +0x24
        int m_unk_28; // +0x28
        int m_unk_2C; // +0x2C
        int m_unk_30; // +0x30
    };
    ~grid_index_box();
    HEADER_INLINE grid_index_box(gameswf::grid_index_autosize, const gameswf::index_box<T0> &, int, T0); // 0x3e3576
    HEADER_INLINE int get_containing_cell_clamped(const gameswf::index_point<T0> &) const; // 0x3e1d5a
    HEADER_INLINE void add(const gameswf::index_box<T0> &, T1); // 0x3e2a38
    HEADER_INLINE typename gameswf::grid_index_box<T0, T1>::iterator begin(const gameswf::index_box<T0> &); // 0x3e3b26

    gameswf::index_box<T0> m_unk_0; // +0x0
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    const gameswf::array<gameswf::grid_entry_box<T0, bool> *> *m_unk_1C; // +0x1C
};
}
