#include "glitch/scene/CParticleFadeOutAffector.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::CParticleFadeOutAffector::setFadeOutTime(float value)
{
    m_fadeOutTime = value;
}

float glitch::scene::CParticleFadeOutAffector::getFadeOutTime() const
{
    return m_fadeOutTime;
}
