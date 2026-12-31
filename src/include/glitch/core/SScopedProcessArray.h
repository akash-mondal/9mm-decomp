#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
void *allocProcessBuffer(int);
void releaseProcessBuffer(void *);

// size about 0x4 (never allocated alone), from glitch::core::SScopedProcessArray<unsigned short>
template<typename T0> struct SScopedProcessArray {
    SScopedProcessArray() : m_data(0) {}
    explicit SScopedProcessArray(T0 *data) : m_data(data) {}
    explicit SScopedProcessArray(int count) : m_data(static_cast<T0 *>(glitch::core::allocProcessBuffer(count * sizeof(T0)))) {}
    ~SScopedProcessArray() { reset(); }
    T0 *get() const { return m_data; }
    T0 &operator[](int index) const { return m_data[index]; }
    void reset() { release(reinterpret_cast<void *&>(m_data)); }
    void reset(T0 *data)
    {
        if (m_data)
            glitch::core::releaseProcessBuffer(m_data);
        m_data = data;
    }
    static void release(void *&buffer)
    {
        if (buffer)
            glitch::core::releaseProcessBuffer(buffer);
        buffer = 0;
    }
    HEADER_INLINE void reset(int count) // 0x37d654
    {
        if (m_data)
            glitch::core::releaseProcessBuffer(m_data);
        m_data = static_cast<T0 *>(glitch::core::allocProcessBuffer(count * sizeof(T0)));
    }

    T0 *m_data; // +0x0
};
}}
