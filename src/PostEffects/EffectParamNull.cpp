#include "game/PostEffects.h"
#include "glitch/video/CMaterial.h"

void PostEffects::EffectParamNull::Apply()
{
}

void PostEffects::EffectParamNull::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    boost::intrusive_ptr<glitch::video::CMaterial> keepAlive(material);
    EffectParam::Init(material);
}
