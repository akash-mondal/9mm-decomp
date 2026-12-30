#include "glitch/scene/CParticleRingEmitter.h"

const glitch::core::vector3df &glitch::scene::CParticleRingEmitter::getDirection() const
{
    return m_direction;
}

void glitch::scene::CParticleRingEmitter::setRadius(float value)
{
    m_radius = value;
}

void glitch::scene::CParticleRingEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

const glitch::video::SColor &glitch::scene::CParticleRingEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

unsigned int glitch::scene::CParticleRingEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int glitch::scene::CParticleRingEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

float glitch::scene::CParticleRingEmitter::getRadius() const
{
    return m_radius;
}

const glitch::core::vector3df &glitch::scene::CParticleRingEmitter::getCenter() const
{
    return m_center;
}

const glitch::video::SColor &glitch::scene::CParticleRingEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

void glitch::scene::CParticleRingEmitter::setRingThickness(float value)
{
    m_ringThickness = value;
}

void glitch::scene::CParticleRingEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}
