#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen, from SmoothValue<glitch::core::vector3df>
template<typename T0> struct SmoothValue {
    T0 m_value; // +0x0
    std::deque<std::pair<T0, int> > m_samples; // behind the value
    void clear(const T0 &value)
    {
        m_value = value;
        m_samples.clear();
    }
    HEADER_INLINE SmoothValue<T0> *smooth(const T0 &value, int time, float factor, int timeLimit) // 0xd8f88
    {
        m_samples.push_front(std::pair<T0, int>(value, time));
        while (!m_samples.empty() && time - m_samples.rbegin()->second > timeLimit)
            m_samples.pop_back();
        m_value = m_samples[0].first;
        float weight = factor;
        float total = 1.0f;
        for (int i = 1; i < static_cast<int>(m_samples.size()); ++i) {
            m_value += m_samples[i].first * weight;
            total += weight;
            weight *= factor;
        }
        m_value /= total;
        return this;
    }
};
