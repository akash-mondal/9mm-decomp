#include "glitch/scene/CParticleMeshEmitter.h"
#include "functions.h"
#include "globals.h"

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
