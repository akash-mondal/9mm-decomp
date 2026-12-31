#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace res {
// size about 0x10 (never allocated alone), from glitch::res::onDemand<glitch::collada::SAnimationData>
template<typename T0> struct onDemand {
    HEADER_INLINE glitch::res::onDemandPointer<T0> get(glitch::res::onDemandReader &); // 0x3c59b4
    void drop()
    {
        if (--m_unk_0 == 0) {
            delete[] reinterpret_cast<char *>(m_unk_C);
            m_unk_C = 0;
        }
    }
    int m_unk_0; // +0x0, uses
    int m_unk_4; // +0x4, offset in the file
    int m_unk_8; // +0x8, size
    T0 *m_unk_C; // +0xC, the loaded data
};
}}
