#include "glitch/scene/CParticleAnimatedMeshSceneNodeEmitter.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/SParticle.h"
#include "glitch/scene/IAnimatedMeshSceneNode.h"
#include "glitch/video/SColor.h"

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

float glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getNormalDirectionModifier() const
{
    return m_normalDirectionModifier;
}

bool glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::isUsingNormalDirection() const
{
    return m_useNormalDirection;
}

glitch::scene::IAnimatedMeshSceneNode *glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::getAnimatedMeshSceneNode() const
{
    return m_animatedMeshSceneNode;
}

void glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

void glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::setUseNormalDirection(bool value)
{
    m_useNormalDirection = value;
}

int glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::emitt(unsigned int value, unsigned int value2, glitch::scene::SParticle *&particle)
{
    return 0;
}

void glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::setDirection(const glitch::core::vector3df &value)
{
    m_direction.X = value.X;
    m_direction.Y = value.Y;
    m_direction.Z = value.Z;
}

void glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::setMaxStartColor(const glitch::video::SColor &value)
{
    m_maxStartColor = value;
}

void glitch::scene::CParticleAnimatedMeshSceneNodeEmitter::setMinStartColor(const glitch::video::SColor &value)
{
    m_minStartColor = value;
}
