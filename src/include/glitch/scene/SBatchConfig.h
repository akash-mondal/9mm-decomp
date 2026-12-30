#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/detail/material.h"
#include "glitch/video/detail/renderpass/SRenderState.h"
#include "glitch/video/CMaterial.h"
#include "glitch/scene/CMeshBuffer.h"

namespace glitch { namespace scene {
// size about 0x2C (never allocated alone)
struct SBatchConfig {
    HEADER_IMPLICIT(HEADER_INLINE ~SBatchConfig();) // 0x354f3e
    HEADER_IMPLICIT(HEADER_INLINE glitch::scene::SBatchConfig &operator=(const glitch::scene::SBatchConfig &);) // 0x354ec2

    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_0; // +0x0
    glitch::video::detail::renderpass::SRenderState m_unk_4; // +0x4
    glitch::video::detail::material::SRenderState m_unk_24; // +0x24, empty
    boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_referenceCounted; // +0x28
};
}}
SIZE_IS(glitch::scene::SBatchConfig, 0x2C); // estimated
AT(glitch::scene::SBatchConfig, m_unk_0, 0x0);
AT(glitch::scene::SBatchConfig, m_unk_4, 0x4);
AT(glitch::scene::SBatchConfig, m_referenceCounted, 0x28);
