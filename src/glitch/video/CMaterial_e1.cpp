#include "glitch/video/CMaterial.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/detail/material.h"

bool glitch::video::CMaterial::operator==(const glitch::video::CMaterial &material) const
{
    bool ok = material.getTechnique();
    bool ok2 = getTechnique();
    return equals(ok2, material, ok);
}

void glitch::video::CMaterial::reset(const glitch::video::detail::material::SRenderState *renderState)
{
    m_stateWithoutRenderState.m_unk_0 = 0;
    m_stateWithoutRenderState.m_unk_3 = 0;
    m_stateWithoutRenderState.m_unk_2 = 0xff;
    m_stateWithoutRenderState.m_unk_1 = 0xff;
    init(reinterpret_cast<unsigned char **>(m_unk_4.get())[9], renderState, 1);
}
