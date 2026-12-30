#include "glitch/scene/CParticleAnimatedMeshSceneNodeEmitter.h"
#include "functions.h"
#include "globals.h"

bool glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getEveryMeshVertex() const
{
    return m_everyMeshVertex;
}

const glitch::core::vector3df &glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getDirection() const
{
    return *&m_direction;
}

void glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::setEveryMeshVertex(bool value)
{
    m_everyMeshVertex = value;
}

void glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::setNormalDirectionModifier(float value)
{
    m_normalDirectionModifier = value;
}

unsigned int glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

void glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}
