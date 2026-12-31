#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/detail/material_renderer_manager.h"
#include "glitch/video/SShaderParameterDef.h"

#include "glitch/video/SRenderPass.h"
#include "glitch/video/STechnique.h"

namespace glitch { namespace video {
// size about 0x28 (never allocated alone)
struct CMaterialRenderer {
    CMaterialRenderer(glitch::video::IVideoDriver *, unsigned short, const char *, const glitch::video::detail::material_renderer_manager::STechniqueList &, unsigned short, unsigned short, const glitch::video::SShaderParameterDef *const *, unsigned int, unsigned short, const unsigned short *); // 0x376ba0
    ~CMaterialRenderer(); // 0x377134
    unsigned short getParameterID(glitch::video::E_SHADER_PARAMETER_TYPE, unsigned short) const; // 0x37415e
    void setRenderState(unsigned char, unsigned char, const glitch::video::detail::renderpass::SRenderState &); // 0x37682c
    unsigned short getBindedLightCount(unsigned char, unsigned char) const; // 0x3768c4
    unsigned char getTechniqueID(const char *) const; // 0x37699e
    unsigned short getParameterID(const char *, unsigned short) const; // 0x376ae0
    static boost::intrusive_ptr<glitch::video::CMaterialRenderer> allocate(glitch::video::IVideoDriver *, unsigned short, const char *, const glitch::video::detail::material_renderer_manager::STechniqueList &, unsigned short, const glitch::video::SShaderParameterDef *const *, unsigned int, unsigned short, const unsigned short *); // 0x377442

    // used by IMaterialParameters
    const glitch::video::SShaderParameterDef *getParameterDef(unsigned short id) const { const bool isValid = id < getParameterCount(); return isValid ? &m_unk_20[id] : 0; }
    glitch::video::SRenderPass &getRenderPass(unsigned char technique, unsigned char pass) const { return m_unk_18[technique].m_renderPass[pass]; }
    unsigned char getTechniqueCount() const { return m_unk_10; }
    const glitch::video::STechnique &getTechnique(unsigned char technique) const { return m_unk_18[technique]; }
    unsigned short getParameterCount() const { return m_unk_E; }
    char *getParameterBlock() const { return reinterpret_cast<char *>(const_cast<unsigned char *>(m_unk_24)); }
    enum { TracksParameterChanges = false };
    void setParametersDirty() {}

    int m_unk_0; // +0x0, the references
    glitch::video::IVideoDriver *m_videoDriver; // +0x4
    const char *m_unk_8; // +0x8
    unsigned short m_unk_C; // +0xC
    unsigned short m_unk_E; // +0xE
    unsigned char m_unk_10; // +0x10
    bool m_unk_11; // +0x11
    unsigned int m_unk_14; // +0x14
    glitch::video::STechnique *m_unk_18; // +0x18
    glitch::video::SRenderPass *m_unk_1C; // +0x1C
    glitch::video::SShaderParameterDef *m_unk_20; // +0x20
    const unsigned char *m_unk_24; // +0x24
};
}}
SIZE_IS(glitch::video::CMaterialRenderer, 0x28); // estimated
AT(glitch::video::CMaterialRenderer, m_unk_0, 0x0);
AT(glitch::video::CMaterialRenderer, m_unk_11, 0x11);
AT(glitch::video::CMaterialRenderer, m_unk_24, 0x24);
