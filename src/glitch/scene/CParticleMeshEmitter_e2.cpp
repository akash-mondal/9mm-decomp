#include "glitch/scene/CParticleMeshEmitter.h"

unsigned int glitch::scene::CParticleMeshEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

int glitch::scene::CParticleMeshEmitter::getMBNumber() const
{
    return m_mbNumber;
}

const glitch::video::SColor &glitch::scene::CParticleMeshEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

unsigned int glitch::scene::CParticleMeshEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int glitch::scene::CParticleMeshEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

bool glitch::scene::CParticleMeshEmitter::getUseNormalDirection() const
{
    return m_useNormalDirection;
}

const glitch::video::SColor &glitch::scene::CParticleMeshEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

int glitch::scene::CParticleMeshEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticleMeshEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}
