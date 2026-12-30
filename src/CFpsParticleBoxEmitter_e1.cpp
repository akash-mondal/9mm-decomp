#include "game/CFpsParticleBoxEmitter.h"

extern "C" void __cxa_pure_virtual()
{
}

void CFpsParticleBoxEmitter::setSpeedVariation(unsigned int speedVariation)
{
    m_speedVariation = speedVariation;
}

void CFpsParticleBoxEmitter::setMinParticlesPerSecond(unsigned int particlesPerSecond)
{
    m_minParticlesPerSecond = particlesPerSecond;
}

void CFpsParticleBoxEmitter::setMaxParticlesPerSecond(unsigned int particlesPerSecond)
{
    m_maxParticlesPerSecond = particlesPerSecond;
}

void CFpsParticleBoxEmitter::setParticleWidth(unsigned int width)
{
    m_particleWidth = width;
}

void CFpsParticleBoxEmitter::setParticleHeight(unsigned int height)
{
    m_particleHeight = height;
}

void CFpsParticleBoxEmitter::setSizeVariation(int variation)
{
    m_sizeVariation = variation;
}

void CFpsParticleBoxEmitter::setMinStartColor(const glitch::video::SColor &color)
{
    m_minStartColor = color;
}

void CFpsParticleBoxEmitter::setMaxStartColor(const glitch::video::SColor &color)
{
    m_maxStartColor = color;
}

const glitch::core::vector3df &CFpsParticleBoxEmitter::getDirection() const
{
    return m_direction;
}

unsigned int CFpsParticleBoxEmitter::getSpeedVariation() const
{
    return m_speedVariation;
}

unsigned int CFpsParticleBoxEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

unsigned int CFpsParticleBoxEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

unsigned int CFpsParticleBoxEmitter::getParticleWidth() const
{
    return m_particleWidth;
}

CFpsParticleBoxEmitter::~CFpsParticleBoxEmitter()
{
}
