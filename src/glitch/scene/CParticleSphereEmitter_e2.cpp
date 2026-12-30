#include "glitch/scene/CParticleSphereEmitter.h"
#include "functions.h"
#include "globals.h"

int glitch::scene::CParticleSphereEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticleSphereEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}
