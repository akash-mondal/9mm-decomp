#include "glitch/scene/CParticleRingEmitter.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"

const glitch::core::vector3df &glitch::scene::CParticleRingEmitter::getDirection() const
{
    return *&m_direction;
}

void glitch::scene::CParticleRingEmitter::setRadius(float value)
{
    m_radius = value;
}

void glitch::scene::CParticleRingEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

CGameObject **glitch::scene::CParticleRingEmitter::getMinStartColor() const
{
    return &m_minStartColor;
}

unsigned int glitch::scene::CParticleRingEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int glitch::scene::CParticleRingEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}
