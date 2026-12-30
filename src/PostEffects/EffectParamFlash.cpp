#include "game/PostEffects.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/detail/IMaterialParameters.h"

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial>> CMaterialParameters;

PostEffects::EffectParamFlash::EffectParamFlash()
    : m_unk_10()
{
}

bool PostEffects::EffectParamFlash::NeedsBufferRefresh()
{
    return !m_unk_20;
}

void PostEffects::EffectParamFlash::Activate()
{
    m_unk_20 = false;
}

void PostEffects::EffectParamFlash::Apply()
{
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_26, 0, m_unk_10);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_22, 0, m_unk_8);
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_24, 0, m_unk_C);
    m_unk_20 = true;
}

void PostEffects::EffectParamFlash::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    {
        boost::intrusive_ptr<glitch::video::CMaterial> copy(material);
        m_material = copy;
    }

    m_unk_26 = m_material->m_unk_4->getParameterID("threshold", 0);
    m_unk_10.X = 0.0f;
    m_unk_10.Y = 0.0f;
    m_unk_10.Z = 0.0f;
    m_unk_10.W = 0.0f;

    m_unk_22 = m_material->m_unk_4->getParameterID("blurOffsetX", 0);
    m_unk_8 = 0.004f;

    m_unk_24 = m_material->m_unk_4->getParameterID("blurOffsetY", 0);
    m_unk_C = 0.005f;
}
