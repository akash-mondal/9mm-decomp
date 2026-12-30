#include "glitch/scene/CParticleMeshEmitter.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/SParticle.h"
#include "glitch/video/SColor.h"

bool glitch::scene::CParticleMeshEmitter::getEveryMeshVertex() const
{
    return m_everyMeshVertex;
}

void glitch::scene::CParticleMeshEmitter::setNormalDirectionModifier(float value)
{
    m_normalDirectionModifier = value;
}

void glitch::scene::CParticleMeshEmitter::setUseNormalDirection(bool value)
{
    m_useNormalDirection = value;
}

float glitch::scene::CParticleMeshEmitter::getNormalDirectionModifier() const
{
    return m_normalDirectionModifier;
}

void glitch::scene::CParticleMeshEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

const glitch::core::vector3df &glitch::scene::CParticleMeshEmitter::getDirection() const
{
    return m_direction;
}

bool glitch::scene::CParticleMeshEmitter::isUsingNormalDirection() const
{
    return m_useNormalDirection;
}

void glitch::scene::CParticleMeshEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

void glitch::scene::CParticleMeshEmitter::setEveryMeshVertex(bool value)
{
    m_everyMeshVertex = value;
}

int glitch::scene::CParticleMeshEmitter::emitt(unsigned int value, unsigned int value2, glitch::scene::SParticle *&particle)
{
    return 0;
}

glitch::scene::CParticleMeshEmitter::~CParticleMeshEmitter()
{
}

void glitch::scene::CParticleMeshEmitter::setDirection(const glitch::core::vector3df &value)
{
    m_direction.X = value.X;
    m_direction.Y = value.Y;
    m_direction.Z = value.Z;
}

void glitch::scene::CParticleMeshEmitter::setMaxStartColor(const glitch::video::SColor &value)
{
    m_maxStartColor = value;
}

void glitch::scene::CParticleMeshEmitter::setMinStartColor(const glitch::video::SColor &value)
{
    m_minStartColor = value;
}
