#include "glitch/scene/CParticleRingEmitter.h"
#include "functions.h"
#include "globals.h"

float glitch::scene::CParticleRingEmitter::getRingThickness() const
{
    return m_ringThickness;
}

int glitch::scene::CParticleRingEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticleRingEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}

unsigned int glitch::scene::CParticleRingEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}
