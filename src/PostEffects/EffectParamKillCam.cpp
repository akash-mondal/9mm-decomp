#include "game/PostEffects.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/detail/IMaterialParameters.h"

typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

void PostEffects::EffectParamKillCam::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    {
        boost::intrusive_ptr<glitch::video::CMaterial> copy(material);
        m_material = copy;
    }

    m_unk_10 = m_material.get()->m_unk_4.get()->getParameterID("desaturate", 0);
    m_unk_C = 0.5f;
}

void PostEffects::EffectParamKillCam::Apply()
{
    reinterpret_cast<CMaterialParameters *>(m_material.get())->setParameter(m_unk_10, 0, m_unk_C);
    ++m_unk_8;
}

void PostEffects::EffectParamKillCam::Activate()
{
    m_unk_8 = 0;
}

bool PostEffects::EffectParamKillCam::NeedsSceneRedraw()
{
    return m_unk_8 <= 1;
}

bool PostEffects::EffectParamKillCam::NeedsBufferRefresh()
{
    return m_unk_8 <= 1;
}
