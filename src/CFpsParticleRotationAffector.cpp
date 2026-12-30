#include "game/CFpsParticleRotationAffector.h"
#include "functions.h"
#include "globals.h"

const glitch::core::vector3df &CFpsParticleRotationAffector::getMaxSpeed() const
{
    return *&m_maxSpeed;
}

void CFpsParticleRotationAffector::setEndTimePercent(float value)
{
    m_endTimePercent = value;
}

float CFpsParticleRotationAffector::getStartTimePercent() const
{
    return m_startTimePercent;
}

float CFpsParticleRotationAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

const glitch::core::vector3df &CFpsParticleRotationAffector::getMinSpeed() const
{
    return *&m_minSpeed;
}

void CFpsParticleRotationAffector::setStartTimePercent(float value)
{
    m_startTimePercent = value;
}
