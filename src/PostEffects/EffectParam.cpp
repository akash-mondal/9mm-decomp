#include "game/PostEffects.h"

void PostEffects::EffectParam::Init(boost::intrusive_ptr<glitch::video::CMaterial> material)
{
    m_material = material;
}

void PostEffects::EffectParam::Apply()
{
}

void PostEffects::EffectParam::Activate()
{
}

bool PostEffects::EffectParam::NeedsBufferRefresh()
{
    return true;
}

bool PostEffects::EffectParam::NeedsSceneRedraw()
{
    return true;
}

float PostEffects::EffectParam::GetDownScaleFactor()
{
    return 1.0f;
}
