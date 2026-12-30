#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace memory { extern unsigned char Matrix4Pool[24]; }} // a boost::object_pool of matrices: its first word is the first free place
namespace glitch { namespace video {
// size about 0x8 (never allocated alone)
struct STransformationSource {
    FORCE_INLINE ~STransformationSource()
    {
        if (!m_unk_4) {
            void *&firstFree = *reinterpret_cast<void **>(memory::Matrix4Pool);
            *reinterpret_cast<void **>(m_unk_0) = firstFree;
            firstFree = m_unk_0;
        }
        m_unk_0 = NULL;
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
