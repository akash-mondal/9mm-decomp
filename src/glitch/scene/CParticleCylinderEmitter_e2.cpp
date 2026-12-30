#include "glitch/scene/CParticleCylinderEmitter.h"
#include "functions.h"
#include "globals.h"

int glitch::scene::CParticleCylinderEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticleCylinderEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

unsigned int glitch::scene::CParticleCylinderEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}
