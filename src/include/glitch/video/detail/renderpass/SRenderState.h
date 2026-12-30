#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace video { namespace detail { namespace renderpass {
// size about 0x20 (never allocated alone)
struct SRenderState {
    HEADER_INLINE SRenderState(); // 0x352bc4
    HEADER_INLINE SRenderState(const glitch::video::SRenderState &); // 0x37d130

    unsigned int m_unk_0; // +0x0
    unsigned int m_unk_4; // +0x4
    glitch::video::SColor m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
};
}}}}
SIZE_IS(glitch::video::detail::renderpass::SRenderState, 0x20); // estimated
AT(glitch::video::detail::renderpass::SRenderState, m_unk_0, 0x0);
AT(glitch::video::detail::renderpass::SRenderState, m_unk_10, 0x10);
AT(glitch::video::detail::renderpass::SRenderState, m_unk_1C, 0x1C);
