#include "glitch/video/CMaterial.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/detail/material.h"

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
