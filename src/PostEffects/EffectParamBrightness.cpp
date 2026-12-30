#include "game/PostEffects.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/detail/IMaterialParameters.h"

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

void PostEffects::EffectParamBrightness::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    {
        boost::intrusive_ptr<glitch::video::CMaterial> copy(material);
        m_material = copy;
    }

    m_unk_E = m_material->m_unk_4->getParameterID("brightness", 0);
    m_unk_8 = 1.0f;
}

void PostEffects::EffectParamBrightness::Apply()
{
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_E, 0, m_unk_8);
    m_unk_C = true;
}

void PostEffects::EffectParamBrightness::Activate()
{
    m_unk_C = false;
}

float PostEffects::EffectParamBrightness::GetDownScaleFactor()
{
    return 0.75f;
}
