#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size not seen, from gameswf::array<glitch::core::vector2df>
template<typename T0> struct array {
    typedef T0 value_type;
    typedef T0 *iterator;
    typedef const T0 *const_iterator;
    // inlined everywhere in the original (from gameswf)
    FORCE_INLINE array() : m_unk_0(NULL), m_unk_4(0), m_unk_8(0), m_unk_C(false) {}
    FORCE_INLINE array(T0 *buffer, int capacity) : m_unk_0(buffer), m_unk_4(0), m_unk_8(capacity), m_unk_C(true) {} // on memory of the caller
    FORCE_INLINE ~array() throw() { release_buffer(); }
    FORCE_INLINE T0 &operator[](int index) { return m_unk_0[index]; }
    FORCE_INLINE const T0 &operator[](int index) const { return m_unk_0[index]; }
    FORCE_INLINE int size() const { return m_unk_4; }
    FORCE_INLINE T0 &front() { return m_unk_0[0]; }
    FORCE_INLINE const T0 &front() const { return m_unk_0[0]; }
    FORCE_INLINE T0 &back() { return (*this)[m_unk_4 - 1]; }
    FORCE_INLINE const T0 &back() const { return (*this)[m_unk_4 - 1]; }
    FORCE_INLINE iterator begin() { return m_unk_0; }
    FORCE_INLINE iterator end() { return m_unk_0 + m_unk_4; }
    FORCE_INLINE const_iterator begin() const { return m_unk_0; }
    FORCE_INLINE const_iterator end() const { return m_unk_0 + m_unk_4; }
    FORCE_INLINE void pop_back() { resize(m_unk_4 - 1); }
    FORCE_INLINE void clear() { resize(0); } // keeps the memory
    FORCE_INLINE void append(const array<T0> &other) { append(other.m_unk_0, other.m_unk_4); }

    // reserve, resize and release_buffer are functions of the program for every type; the others only for some types: bodies below
    HEADER_INLINE array(const gameswf::array<T0> &); // 0x439af0
    HEADER_INLINE void reserve(int) throw(); // 0x439a0e
    HEADER_INLINE void resize(int) throw(); // 0x439a92
    HEADER_INLINE void append(const T0 *, int); // 0x439b9e
    HEADER_INLINE void release_buffer() throw(); // 0x43a930
    HEADER_INLINE void remove(int); // 0x41fbb4
    HEADER_INLINE void operator=(const gameswf::array<T0> &); // 0x3d404e
    HEADER_INLINE void insert(int, const T0 &); // 0x3f5a3e
    template<typename M0> void push_back(const M0 &) throw(); // 0x3dd740

    T0 *m_unk_0; // +0x0
    int m_unk_4; // +0x4 size
    int m_unk_8; // +0x8 capacity
    bool m_unk_C; // +0xC memory belongs to somebody else: reserve does nothing
};
template<typename T0> FORCE_INLINE array<T0>::array(const array<T0> &other) : m_unk_0(NULL), m_unk_4(0), m_unk_8(0), m_unk_C(false) { operator=(other); }
template<typename T0> FORCE_INLINE void array<T0>::operator=(const array<T0> &other)
{
    resize(other.m_unk_4);
    for (int i = 0; i < m_unk_4; ++i)
        m_unk_0[i] = other.m_unk_0[i];
}
template<typename T0> template<typename M0> FORCE_INLINE void array<T0>::push_back(const M0 &value) throw()
{
    const int newSize = m_unk_4 + 1;
    if (m_unk_8 < newSize)
        reserve(newSize + (newSize >> 1));
    if (T0 *place = m_unk_0 + m_unk_4) // NULL when there was no memory
        new (place) T0(value);
    m_unk_4 = newSize;
}
template<typename T0> FORCE_INLINE void array<T0>::remove(int index)
{
    if (m_unk_4 == 1) {
        resize(0);
        return;
    }
    m_unk_0[index].~T0();
    memmove((void *)(m_unk_0 + index), (const void *)(m_unk_0 + index + 1), sizeof(T0) * (m_unk_4 - 1 - index));
    --m_unk_4;
}
template<typename T0> FORCE_INLINE void array<T0>::append(const T0 *values, int count)
{
    if (count > 0) {
        const int oldSize = m_unk_4;
        resize(oldSize + count);
        for (int i = 0; i < count; ++i)
            m_unk_0[oldSize + i] = values[i];
    }
}
template<typename T0> FORCE_INLINE void array<T0>::insert(int index, const T0 &value)
{
    resize(m_unk_4 + 1);
    if (index < m_unk_4 - 1)
        memmove((void *)(m_unk_0 + index + 1), (const void *)(m_unk_0 + index), sizeof(T0) * (m_unk_4 - 1 - index));
    if (T0 *place = m_unk_0 + index)
        new (place) T0(value);
}
}
