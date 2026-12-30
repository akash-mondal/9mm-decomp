#include "glitch/scene/CParticleSizeAffector.h"
#include "functions.h"
#include "globals.h"

float glitch::scene::CParticleSizeAffector::getVariation() const
{
    return m_variation;
}

void glitch::scene::CParticleSizeAffector::setFadeForTime(float value)
{
    m_fadeForTime = value;
}

void glitch::scene::CParticleSizeAffector::setVariation(float value)
{
    m_variation = value;
}

void glitch::scene::CParticleSizeAffector::setTargetSize(float value)
{
    m_targetSize = value;
}

float glitch::scene::CParticleSizeAffector::getFadeForTime() const
{
    return m_fadeForTime;
}

float glitch::scene::CParticleSizeAffector::getGrowForTime() const
{
    return m_growForTime;
}

float glitch::scene::CParticleSizeAffector::getTargetSize() const
{
    return m_targetSize;
}

void glitch::scene::CParticleSizeAffector::setGrowForTime(float value)
{
    m_growForTime = value;
}
