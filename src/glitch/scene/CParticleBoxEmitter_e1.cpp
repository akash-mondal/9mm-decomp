#include "glitch/scene/CParticleBoxEmitter.h"
#include "game/CGameObject.h"
#include "functions.h"
#include "globals.h"

const glitch::core::aabbox3df &glitch::scene::CParticleBoxEmitter::getBox() const
{
    return *&m_box;
}

CGameObject **glitch::scene::CParticleBoxEmitter::getMaxStartColor() const
{
    return &m_maxStartColor;
}

void glitch::scene::CParticleBoxEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

unsigned int glitch::scene::CParticleBoxEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

unsigned int glitch::scene::CParticleBoxEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

unsigned int glitch::scene::CParticleBoxEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

void glitch::scene::CParticleBoxEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

int glitch::scene::CParticleBoxEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticleBoxEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}

CGameObject **glitch::scene::CParticleBoxEmitter::getMinStartColor() const
{
    return &m_minStartColor;
}

const glitch::core::vector3df &glitch::scene::CParticleBoxEmitter::getDirection() const
{
    return m_direction;
}
