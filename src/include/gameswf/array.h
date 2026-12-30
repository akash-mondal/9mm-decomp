#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size not seen, from gameswf::array<glitch::core::vector2df>
template<typename T0> struct array {
    array() : m_unk_0(NULL), m_unk_4(0), m_unk_8(0), m_unk_C(false) {}
    array(const gameswf::array<T0> &); // 0x439af0
    void reserve(int); // 0x439a0e
    void resize(int); // 0x439a92
    void append(const T0 *, int); // 0x439b9e
    void release_buffer(); // 0x43a930
    void remove(int); // 0x41fbb4
    void operator=(const gameswf::array<T0> &); // 0x3d404e
    void insert(int, const T0 &); // 0x3f5a3e
    template<typename M0> void push_back(const M0 &); // 0x3dd740

    T0 *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
};
}
