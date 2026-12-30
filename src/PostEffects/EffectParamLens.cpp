#include "game/PostEffects.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/detail/IMaterialParameters.h"

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

void PostEffects::EffectParamLens::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    {
        boost::intrusive_ptr<glitch::video::CMaterial> copy(material);
        m_material = copy;
    }

    m_unk_18 = m_material->m_unk_4->getParameterID("scale", 0);
    m_unk_8 = -0.25f;

    m_unk_1A = m_material->m_unk_4->getParameterID("uvScale", 0);
    m_unk_C = 1.0f;

    m_unk_1C = m_material->m_unk_4->getParameterID("offsetX", 0);
    m_unk_10 = 0.03125f;

    m_unk_1E = m_material->m_unk_4->getParameterID("offsetY", 0);
    m_unk_14 = 0.1875f;
}

void PostEffects::EffectParamLens::Apply()
{
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_18, 0, m_unk_8);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_1A, 0, m_unk_C);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_1C, 0, m_unk_10);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_1E, 0, m_unk_14);
}
