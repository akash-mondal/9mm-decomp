#include "game/PostEffects.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/IRenderTarget.h"
#include "functions.h"
#include "globals.h"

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

void glitch::video::IVideoDriver::setViewport(const glitch::core::recti &value)
{
    glitch::video::IRenderTarget *renderTarget = (&*m_unk_A0.end())[-1].get();
    renderTarget->setViewport(value);
}
