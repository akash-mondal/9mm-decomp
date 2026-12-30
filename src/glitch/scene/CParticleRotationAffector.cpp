#include "glitch/scene/CParticleRotationAffector.h"
#include "functions.h"
#include "globals.h"

const glitch::core::vector3df &glitch::scene::CParticleRotationAffector::getPivotPoint() const
{
    return *&m_pivotPoint;
}

const glitch::core::vector3df &glitch::scene::CParticleRotationAffector::getSpeed() const
{
    return m_speed;
}
