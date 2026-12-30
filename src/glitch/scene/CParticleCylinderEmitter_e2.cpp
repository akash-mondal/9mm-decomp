#include "glitch/scene/CParticleCylinderEmitter.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"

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

unsigned int glitch::scene::CParticleCylinderEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}

CGameObject **glitch::scene::CParticleCylinderEmitter::getMaxStartColor() const
{
    return &m_maxStartColor;
}

CGameObject **glitch::scene::CParticleCylinderEmitter::getMinStartColor() const
{
    return &m_minStartColor;
}

unsigned int glitch::scene::CParticleCylinderEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}
