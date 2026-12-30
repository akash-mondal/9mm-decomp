#include "glitch/scene/CParticleAnimatedMeshSceneNodeEmitter.h"

unsigned int glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

const glitch::video::SColor &glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

int glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getMBNumber() const
{
    return m_mbNumber;
}

bool glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getUseNormalDirection() const
{
    return m_useNormalDirection;
}

const glitch::video::SColor &glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

int glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}
