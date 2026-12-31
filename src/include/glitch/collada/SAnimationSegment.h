#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/res/onDemand.h"
#include "glitch/res/onDemandPointer.h"

namespace glitch { namespace collada {
// size about 0x18 (never allocated alone)
struct SAnimationSegment {
    HEADER_INLINE glitch::res::onDemandPointer<glitch::collada::SAnimationData> getData(glitch::res::onDemandReader &); // 0x3c5b8c

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    glitch::res::onDemand<glitch::collada::SAnimationData> m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::collada::SAnimationSegment, 0x18); // estimated
AT(glitch::collada::SAnimationSegment, m_unk_0, 0x0);
AT(glitch::collada::SAnimationSegment, m_unk_8, 0x8);
