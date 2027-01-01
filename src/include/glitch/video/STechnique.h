#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0xC (never allocated alone)
struct STechnique {
    STechnique(const glitch::core::SSharedString &name, unsigned char passCount, glitch::video::SRenderPass *passes) : m_unk_0(name), m_unk_4(passCount), m_renderPass(passes) {}
    unsigned char getPassCount() const { return m_unk_4; }
    const glitch::video::SRenderPass &getRenderPass(unsigned char i) const { return m_renderPass[i]; }

    glitch::core::SSharedString m_unk_0; // +0x0, the name
    unsigned char m_unk_4; // +0x4
    bool m_unk_5; // +0x5
    glitch::video::SRenderPass *m_renderPass; // +0x8
};
}}
SIZE_IS(glitch::video::STechnique, 0xC); // estimated
AT(glitch::video::STechnique, m_unk_0, 0x0);
AT(glitch::video::STechnique, m_renderPass, 0x8);
