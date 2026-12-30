#include "glitch/scene/CParticleCylinderEmitter.h"
#include "functions.h"
#include "globals.h"

const glitch::core::vector3df &glitch::scene::CParticleCylinderEmitter::getDirection() const
{
    return *&m_direction;
}

bool glitch::scene::CParticleCylinderEmitter::getOutlineOnly() const
{
    return m_outlineOnly;
}

const glitch::core::vector3df &glitch::scene::CParticleCylinderEmitter::getNormal() const
{
    return *&m_normal;
}

float glitch::scene::CParticleCylinderEmitter::getRadius() const
{
    return m_radius;
}

void glitch::scene::CParticleCylinderEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}
