#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/core/rect.h"

namespace glitch { namespace video { namespace detail { namespace driver {
// size about 0x24 (never allocated alone)
struct SRenderState {
    HEADER_INLINE SRenderState(); // 0x439272

    union {
        unsigned int m_unk_0; // +0x0
        struct { unsigned char m_stencilMask, m_clearStencil; };
    };
    glitch::video::SColor m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    glitch::core::recti m_unk_14; // +0x14
};
}}}}
SIZE_IS(glitch::video::detail::driver::SRenderState, 0x24); // estimated
AT(glitch::video::detail::driver::SRenderState, m_unk_0, 0x0);
AT(glitch::video::detail::driver::SRenderState, m_unk_C, 0xC);
AT(glitch::video::detail::driver::SRenderState, m_unk_14, 0x14);
