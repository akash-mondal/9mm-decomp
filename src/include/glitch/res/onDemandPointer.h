#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/res/onDemand.h"

namespace glitch { namespace res {
// size about 0x4 (never allocated alone), from glitch::res::onDemandPointer<glitch::collada::SAnimationData>
template<typename T0> struct onDemandPointer {
    onDemandPointer() : m_unk_0(0) {}
    explicit onDemandPointer(glitch::res::onDemand<T0> *data) : m_unk_0(data)
    {
        if (m_unk_0)
            ++m_unk_0->m_unk_0;
    }
    onDemandPointer(const onDemandPointer &other) : m_unk_0(other.m_unk_0)
    {
        if (m_unk_0)
            ++m_unk_0->m_unk_0;
    }
    ~onDemandPointer()
    {
        if (m_unk_0) {
            m_unk_0->drop();
            m_unk_0 = 0;
        }
    }
    HEADER_INLINE glitch::res::onDemandPointer<T0> &operator=(const glitch::res::onDemandPointer<T0> &); // 0x3c5a96

    glitch::res::onDemand<T0> *m_unk_0; // +0x0
};
template<typename T0> inline onDemandPointer<T0> &onDemandPointer<T0>::operator=(const onDemandPointer<T0> &other)
{
    if (other.m_unk_0)
        ++other.m_unk_0->m_unk_0;
    if (m_unk_0)
        m_unk_0->drop();
    m_unk_0 = other.m_unk_0;
    return *this;
}
}}
