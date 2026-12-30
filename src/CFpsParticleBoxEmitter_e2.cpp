#include "game/CFpsParticleBoxEmitter.h"

unsigned int CFpsParticleBoxEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}

unsigned int CFpsParticleBoxEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

const glitch::core::aabbox3df &CFpsParticleBoxEmitter::getBox() const
{
    return m_box;
}

void CFpsParticleBoxEmitter::setInitialRotMax(int value)
{
    m_initialRotMax = value;
}

void CFpsParticleBoxEmitter::setInitialRotMin(int value)
{
    m_initialRotMin = value;
}

void CFpsParticleBoxEmitter::setMaxAngleDegreesXZ(int value)
{
    m_maxAngleDegreesXZ = value;
}

void CFpsParticleBoxEmitter::setMaxAngleDegreesYZ(int value)
{
    m_maxAngleDegreesYZ = value;
}

void CFpsParticleBoxEmitter::setMaxAngleDegreesXY(int value)
{
    m_maxAngleDegreesXY = value;
}

void CFpsParticleBoxEmitter::setMaxLifeTime(unsigned int value)
{
    m_maxLifeTime = value;
}

void CFpsParticleBoxEmitter::setMinLifeTime(unsigned int value)
{
    m_minLifeTime = value;
}

const glitch::video::SColor &CFpsParticleBoxEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

const glitch::video::SColor &CFpsParticleBoxEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

int CFpsParticleBoxEmitter::getSizeVariation() const
{
    return m_sizeVariation;
}

unsigned int CFpsParticleBoxEmitter::getParticleHeight() const
{
    return m_particleHeight;
}
