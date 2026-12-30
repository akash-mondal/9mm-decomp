#include "game/PostEffects.h"

void PostEffects::EffectParamNull::Apply()
{
}

void PostEffects::EffectParamNull::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    m_material = material;
}
