#include "glitch/scene/CParticleSphereEmitter.h"
#include "functions.h"
#include "globals.h"

float glitch::scene::CParticleSphereEmitter::getRadius() const
{
    return m_radius;
}

unsigned int glitch::scene::CParticleSphereEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

const glitch::core::vector3df &glitch::scene::CParticleSphereEmitter::getCenter() const
{
    return *&m_center;
}

unsigned int glitch::scene::CParticleSphereEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

const glitch::core::vector3df &glitch::scene::CParticleSphereEmitter::getDirection() const
{
    return *&m_direction;
}

void glitch::scene::CParticleSphereEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}
