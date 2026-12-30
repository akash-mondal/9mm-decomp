#include "glitch/scene/CParticlePointEmitter.h"
#include "game/CGameObject.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::scene::CParticlePointEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

CGameObject **glitch::scene::CParticlePointEmitter::getMinStartColor() const
{
    return &m_minStartColor;
}

void glitch::scene::CParticlePointEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

void glitch::scene::CParticlePointEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

CGameObject **glitch::scene::CParticlePointEmitter::getMaxStartColor() const
{
    return &m_maxStartColor;
}

unsigned int glitch::scene::CParticlePointEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int glitch::scene::CParticlePointEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

const glitch::core::vector3df &glitch::scene::CParticlePointEmitter::getDirection() const
{
    return *&m_direction;
}

int glitch::scene::CParticlePointEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticlePointEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}
