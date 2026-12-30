#include "game/PostEffects.h"

void PostEffects::EffectParamNull::Apply()
{
}

void PostEffects::EffectParamNull::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    boost::intrusive_ptr<glitch::video::CMaterial> copy(material);
    m_material = copy;
}
