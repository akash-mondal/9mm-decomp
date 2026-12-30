#include "game/PostEffects.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"

namespace glitch { namespace video {

inline void intrusive_ptr_add_ref(CMaterial *material)
{
    ++material->m_unk_0;
}

}}

float PostEffects::EffectParamDesaturate::GetDownScaleFactor()
{
    return 0.75f;
}

void PostEffects::EffectParamDesaturate::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    {
        boost::intrusive_ptr<glitch::video::CMaterial> copy(material);
        m_material = copy;
    }

    m_unk_E = m_material.get()->m_unk_4.get()->getParameterID("desaturate", 0);
    m_unk_8 = 0.5f;
}

void PostEffects::EffectParamDesaturate::Activate()
{
    m_unk_C = false;
}

void PostEffects::EffectParamDesaturate::Apply()
{
}
