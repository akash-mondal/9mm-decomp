#include "game/PostEffects.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/detail/IMaterialParameters.h"

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

void PostEffects::EffectParamDepthOfField::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    m_material = material;

    m_unk_10 = m_material->m_unk_4->getParameterID("scale", 0);
    m_unk_8 = 0.004f;

    m_unk_12 = m_material->m_unk_4->getParameterID("focus", 0);
    m_unk_C = 1.4f;
}

void PostEffects::EffectParamDepthOfField::Apply()
{
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_10, 0, m_unk_8);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_12, 0, m_unk_C);
}
