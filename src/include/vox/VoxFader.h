#pragma once
#include "std.h"
#include "fwd.h"

namespace vox {
// Linear ramp from one value to another; used for gains and pitches.
// size 0x14
struct VoxFader {
    VoxFader() : m_start(0.0f), m_end(1.0f), m_time(0.0f), m_duration(0.0f), m_finished(true) {}
    VoxFader(float start, float end, float duration, bool finished = false)
        : m_start(start), m_end(end), m_time(0.0f), m_duration(duration), m_finished(finished) {}
    ~VoxFader() throw() {}

    void Update(float elapsed)
    {
        if (m_time < m_duration) {
            m_time += elapsed;
        } else {
            m_finished = true;
        }
    }

    float GetValue() const
    {
        if (m_time < m_duration) {
            if (m_duration > 0.0f) {
                return m_start + (m_end - m_start) * m_time / m_duration;
            }
            return m_start;
        }
        return m_end;
    }

    float GetRemainingTime() const { return m_duration - m_time; }
    bool IsFinished() const { return m_finished; }

    float m_start; // +0x0
    float m_end; // +0x4
    float m_time; // +0x8
    float m_duration; // +0xC
    bool m_finished; // +0x10
};
}
SIZE_IS(vox::VoxFader, 0x14);
