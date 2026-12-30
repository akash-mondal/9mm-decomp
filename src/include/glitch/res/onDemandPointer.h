#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace res {
// size about 0x4 (never allocated alone), from glitch::res::onDemandPointer<glitch::collada::SAnimationData>
template<typename T0> struct onDemandPointer {
    HEADER_INLINE glitch::res::onDemandPointer<T0> &operator=(const glitch::res::onDemandPointer<T0> &); // 0x3c5a96

    int m_unk_0; // +0x0
};
}}
