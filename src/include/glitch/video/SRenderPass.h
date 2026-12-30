#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x34 (never allocated alone)
struct SRenderPass {

    // the first eight fields are a detail::renderpass::SRenderState
    const glitch::video::detail::renderpass::SRenderState &getRenderState() const { return *reinterpret_cast<const glitch::video::detail::renderpass::SRenderState *>(this); }
    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    float m_unk_C; // +0xC
    glitch::video::SRenderPass *m_renderPass; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    glitch::video::IShader *m_shader; // +0x20
    int m_unk_24; // +0x24
    glitch::video::SShaderParameterBinding *m_buffer; // +0x28
    unsigned short m_unk_2C; // +0x2C
    unsigned short m_unk_2E; // +0x2E
    bool m_unk_30; // +0x30
    char pad_31[3]; // +0x31
};
}}
SIZE_IS(glitch::video::SRenderPass, 0x34); // estimated
AT(glitch::video::SRenderPass, m_unk_0, 0x0);
AT(glitch::video::SRenderPass, m_unk_1C, 0x1C);
AT(glitch::video::SRenderPass, m_unk_30, 0x30);
