#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SRenderState.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace video { namespace detail { namespace renderpass {
// size about 0x20 (never allocated alone)
struct SRenderState {
    HEADER_INLINE SRenderState(); // 0x352bc4
    HEADER_INLINE SRenderState(const glitch::video::SRenderState &); // 0x37d130

    // packed copies of the fields of video::SRenderState
    union {
        unsigned int m_unk_0; // +0x0
        struct {
            unsigned int m_bits0 : 8;
            unsigned int m_bits8 : 8;
            unsigned int m_bits16 : 8;
            unsigned int m_bits24 : 3;
            unsigned int m_bits27 : 3;
            unsigned int m_bits30 : 2;
        };
    };
    union {
        unsigned int m_unk_4; // +0x4
        struct {
            unsigned int m_mode0 : 3;
            unsigned int m_mode3 : 3;
            unsigned int m_mode6 : 3;
            unsigned int m_mode9 : 3;
            unsigned int m_mode12 : 2;
            unsigned int m_mode14 : 2;
            unsigned int m_flag16 : 1;
            unsigned int m_flag17 : 1;
            unsigned int m_flag18 : 1;
            unsigned int m_flag19 : 1;
            unsigned int m_flag20 : 1;
            unsigned int m_flag21 : 1;
            unsigned int m_flag22 : 1;
            unsigned int m_flag23 : 1;
            unsigned int m_flag24 : 1;
            unsigned int m_flag25 : 1;
            unsigned int m_flag26 : 1;
            unsigned int m_flag27 : 1;
            unsigned int m_unused28 : 4;
        };
    };
    glitch::video::SColor m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    glitch::video::SPolygonOffset m_unk_14; // +0x14
    float m_unk_1C; // +0x1C
};
}}}}
SIZE_IS(glitch::video::detail::renderpass::SRenderState, 0x20); // estimated
AT(glitch::video::detail::renderpass::SRenderState, m_unk_0, 0x0);
AT(glitch::video::detail::renderpass::SRenderState, m_unk_10, 0x10);
AT(glitch::video::detail::renderpass::SRenderState, m_unk_1C, 0x1C);
