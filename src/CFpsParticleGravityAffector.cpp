#include "game/CFpsParticleGravityAffector.h"
#include "functions.h"
#include "globals.h"

void CFpsParticleGravityAffector::setEndTimePercent(float value)
{
    m_endTimePercent = value;
}

const glitch::core::vector3df &CFpsParticleGravityAffector::getGravity() const
{
    return *&m_gravity;
}

float CFpsParticleGravityAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

void CFpsParticleGravityAffector::setStartTimePercent(float value)
{
    m_startTimePercent = value;
}
