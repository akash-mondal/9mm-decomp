#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace res {
// size about 0x4 (never allocated alone), from glitch::res::onDemandPointer<glitch::collada::SAnimationData>
template<typename T0> struct onDemandPointer {
    // the loaded data, shared by all pointers to it
    struct SData {
        int m_refCount; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        char *m_data; // +0xC

        void drop()
        {
            if (--m_refCount == 0 && m_data) {
                delete[] m_data;
                m_data = 0;
            }
        }
    };

    onDemandPointer() : m_unk_0(0) {}
    onDemandPointer(const onDemandPointer &other) : m_unk_0(other.m_unk_0)
    {
        if (m_unk_0)
            ++m_unk_0->m_refCount;
    }
    ~onDemandPointer()
    {
        if (m_unk_0) {
            m_unk_0->drop();
            m_unk_0 = 0;
        }
    }
    HEADER_INLINE glitch::res::onDemandPointer<T0> &operator=(const glitch::res::onDemandPointer<T0> &); // 0x3c5a96

    SData *m_unk_0; // +0x0
};
template<typename T0> inline onDemandPointer<T0> &onDemandPointer<T0>::operator=(const onDemandPointer<T0> &other)
{
    if (other.m_unk_0)
        ++other.m_unk_0->m_refCount;
    if (m_unk_0)
        m_unk_0->drop();
    m_unk_0 = other.m_unk_0;
    return *this;
}
}}
