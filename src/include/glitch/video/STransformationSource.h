#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x8 (never allocated alone)
struct STransformationSource {
    void detach(); // 0x33fc18

    glitch::core::matrix4 *m_unk_0; // +0x0
    bool m_unk_4; // +0x4
    char pad_5[3]; // +0x5
};
}}
SIZE_IS(glitch::video::STransformationSource, 0x8); // estimated
AT(glitch::video::STransformationSource, m_unk_0, 0x0);
AT(glitch::video::STransformationSource, m_unk_4, 0x4);
