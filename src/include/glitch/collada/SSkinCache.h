#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x2C (never allocated alone)
struct SSkinCache {
    SSkinCache() {} // only inlined in the original
    HEADER_IMPLICIT(HEADER_INLINE ~SSkinCache();) // 0x2ef9a2

    int m_unk_0; // +0x0
    std::vector<glitch::core::matrix4, glitch::core::SAlignedAllocator<glitch::core::matrix4, 4> > m_unk_4; // +0x4
    std::vector<const glitch::core::matrix4 *, glitch::core::SAllocator<const glitch::core::matrix4 *> > m_unk_10; // +0x10
    std::vector<glitch::core::dual_quaternion, glitch::core::SAllocator<glitch::core::dual_quaternion> > m_unk_1C; // +0x1C
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_28; // +0x28
};
}}
SIZE_IS(glitch::collada::SSkinCache, 0x2C); // estimated
AT(glitch::collada::SSkinCache, m_unk_0, 0x0);
AT(glitch::collada::SSkinCache, m_unk_10, 0x10);
AT(glitch::collada::SSkinCache, m_unk_28, 0x28);
