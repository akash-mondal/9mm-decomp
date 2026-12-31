#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/detail/renderpass/SRenderState.h"
#include "glitch/video/IShader.h"

namespace glitch { namespace video {
// size about 0x34 (never allocated alone)
struct SRenderPass : glitch::video::detail::renderpass::SRenderState {
    SRenderPass(const glitch::video::detail::renderpass::SRenderState &state, const boost::intrusive_ptr<const glitch::video::IShader> &shader, void *bindings)
        : glitch::video::detail::renderpass::SRenderState(state), m_shader(shader), m_unk_24(bindings), m_buffer(0), m_unk_2C(0), m_unk_2E(0), m_unk_30(true)
    {
    }

    // copies state and shader of another pass, with its own bindings
    SRenderPass(const SRenderPass &other, void *ids, glitch::video::SShaderParameterBinding *bindings, unsigned short valueCount, unsigned short textureCount)
        : glitch::video::detail::renderpass::SRenderState(other), m_shader(other.m_shader), m_unk_24(ids), m_buffer(bindings), m_unk_2C(valueCount), m_unk_2E(textureCount), m_unk_30(true)
    {
    }

    const glitch::video::detail::renderpass::SRenderState &getRenderState() const { return *this; }
    boost::intrusive_ptr<const glitch::video::IShader> m_shader; // +0x20
    void *m_unk_24; // +0x24, while the renderer is made: SCreationState::SBinding; then the ids of the parameters
    glitch::video::SShaderParameterBinding *m_buffer; // +0x28
    unsigned short m_unk_2C; // +0x2C
    unsigned short m_unk_2E; // +0x2E
    bool m_unk_30; // +0x30
};
}}
SIZE_IS(glitch::video::SRenderPass, 0x34); // estimated
AT(glitch::video::SRenderPass, m_unk_0, 0x0);
AT(glitch::video::SRenderPass, m_unk_1C, 0x1C);
AT(glitch::video::SRenderPass, m_unk_30, 0x30);
