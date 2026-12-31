#include "glitch/video/CMaterial.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/detail/material.h"
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/detail/IMaterialParameters.h"

bool glitch::video::CMaterial::operator==(const glitch::video::CMaterial &material) const
{
    unsigned char otherTechnique = material.getTechnique();
    unsigned char technique = getTechnique();
    return equals(technique, material, otherTechnique);
}

void glitch::video::CMaterial::reset(const glitch::video::detail::material::SRenderState *renderState)
{
    m_stateWithoutRenderState.m_unk_0 = 0;
    m_stateWithoutRenderState.m_unk_3 = 0;
    m_stateWithoutRenderState.m_unk_2 = 0xff;
    m_stateWithoutRenderState.m_unk_1 = 0xff;
    init(reinterpret_cast<unsigned char **>(m_unk_4.get())[9], renderState, 1);
}

void glitch::video::CMaterial::init(const unsigned char *values, const glitch::video::detail::material::SRenderState *renderState, bool enabled)
{
    glitch::video::CMaterialRenderer *materialRenderer = m_unk_4.get();
    if (!materialRenderer->m_unk_E) {
        return;
    }
    if (enabled) {
        reinterpret_cast<glitch::video::detail::IMaterialParameters<glitch::video::CMaterial, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > *>(this)->dropParameters();
        materialRenderer = m_unk_4.get();
    }
    memcpy(&m_unk_14, values, materialRenderer->m_unk_14);
    reinterpret_cast<glitch::video::detail::IMaterialParameters<glitch::video::CMaterial, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > *>(this)->grabParameters();
}
