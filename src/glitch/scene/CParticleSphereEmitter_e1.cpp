#include "glitch/scene/CParticleSphereEmitter.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColor.h"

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
    return m_center;
}

unsigned int glitch::scene::CParticleSphereEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

const glitch::core::vector3df &glitch::scene::CParticleSphereEmitter::getDirection() const
{
    return m_direction;
}

void glitch::scene::CParticleSphereEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

const glitch::video::SColor &glitch::scene::CParticleSphereEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

const glitch::video::SColor &glitch::scene::CParticleSphereEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

unsigned int glitch::scene::CParticleSphereEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

void glitch::scene::CParticleSphereEmitter::setRadius(float value)
{
    m_radius = value;
}

void glitch::scene::CParticleSphereEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

void glitch::scene::CParticleSphereEmitter::setDirection(const glitch::core::vector3df &value)
{
    m_direction.X = value.X;
    m_direction.Y = value.Y;
    m_direction.Z = value.Z;
}

void glitch::scene::CParticleSphereEmitter::setCenter(const glitch::core::vector3df &value)
{
    m_center.X = value.X;
    m_center.Y = value.Y;
    m_center.Z = value.Z;
}

void glitch::scene::CParticleSphereEmitter::setMaxStartColor(const glitch::video::SColor &value)
{
    m_maxStartColor = value;
}

void glitch::scene::CParticleSphereEmitter::setMinStartColor(const glitch::video::SColor &value)
{
    m_minStartColor = value;
}
