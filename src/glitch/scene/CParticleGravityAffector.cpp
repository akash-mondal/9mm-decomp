#include "glitch/scene/CParticleGravityAffector.h"
#include "functions.h"
#include "globals.h"

const glitch::core::vector3df &glitch::scene::CParticleGravityAffector::getGravity() const
{
    return m_gravity;
}

float glitch::scene::CParticleGravityAffector::getTimeForceLost() const
{
    return m_timeForceLost;
}

void glitch::scene::CParticleGravityAffector::setTimeForceLost(float value)
{
    m_timeForceLost = value;
}
