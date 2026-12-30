#include "game/PostEffects.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/detail/IMaterialParameters.h"

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

void PostEffects::EffectParamRadialBlur::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    m_material = material.get();

    m_unk_14 = m_material.get()->m_unk_4.get()->getParameterID("radiusSQ", 0);
    m_unk_10 = 1.0f;
    m_unk_16 = m_material.get()->m_unk_4.get()->getParameterID("center", 0);
}

void PostEffects::EffectParamRadialBlur::Apply()
{
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_14, 0, m_unk_10);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_16, 0, m_unk_8);
}
