#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen, from SmoothValue<glitch::core::vector3df>
template<typename T0> struct SmoothValue {
    T0 m_value; // +0x0
    std::deque<std::pair<T0, int> > m_samples; // behind the value
    HEADER_INLINE SmoothValue<T0> *smooth(const T0 &, int, float, int); // 0xd8f88
};
