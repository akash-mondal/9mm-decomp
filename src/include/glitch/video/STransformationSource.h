#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAlignedMalloc.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x8 (never allocated alone)
struct STransformationSource {
    STransformationSource() : m_unk_0(NULL), m_unk_4(true) {}
    FORCE_INLINE ~STransformationSource()
    {
        if (!m_unk_4)
            memory::Matrix4Pool.free(m_unk_0);
        m_unk_0 = NULL;
    }
    FORCE_INLINE void attach(glitch::core::matrix4 *matrix) // only inlined in the original
    {
        if (!m_unk_4)
            memory::Matrix4Pool.free(m_unk_0);
        m_unk_4 = true;
        m_unk_0 = matrix;
    }
    HEADER_INLINE void detach(); // 0x33fc18

    glitch::core::matrix4 *m_unk_0; // +0x0
    bool m_unk_4; // +0x4 the matrix belongs to somebody else
    char pad_5[3]; // +0x5
};
}}
SIZE_IS(glitch::video::STransformationSource, 0x8); // estimated
AT(glitch::video::STransformationSource, m_unk_0, 0x0);
AT(glitch::video::STransformationSource, m_unk_4, 0x4);
