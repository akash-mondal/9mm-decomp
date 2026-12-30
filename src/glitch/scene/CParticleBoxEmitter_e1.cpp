#include "glitch/scene/CParticleBoxEmitter.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColor.h"

const glitch::core::aabbox3df &glitch::scene::CParticleBoxEmitter::getBox() const
{
    return m_box;
}

const glitch::video::SColor &glitch::scene::CParticleBoxEmitter::getMaxStartColor() const
{
    return m_maxStartColor;
}

void glitch::scene::CParticleBoxEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

unsigned int glitch::scene::CParticleBoxEmitter::getMinLifeTime() const
{
    return m_minLifeTime;
}

unsigned int glitch::scene::CParticleBoxEmitter::getMinParticlesPerSecond() const
{
    return m_minParticlesPerSecond;
}

unsigned int glitch::scene::CParticleBoxEmitter::getMaxParticlesPerSecond() const
{
    return m_maxParticlesPerSecond;
}

void glitch::scene::CParticleBoxEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

int glitch::scene::CParticleBoxEmitter::getMaxAngleDegrees() const
{
    return m_maxAngleDegrees;
}

unsigned int glitch::scene::CParticleBoxEmitter::getMaxLifeTime() const
{
    return m_maxLifeTime;
}

const glitch::video::SColor &glitch::scene::CParticleBoxEmitter::getMinStartColor() const
{
    return m_minStartColor;
}

const glitch::core::vector3df &glitch::scene::CParticleBoxEmitter::getDirection() const
{
    return m_direction;
}

void glitch::scene::CParticleBoxEmitter::setDirection(const glitch::core::vector3df &value)
{
    m_direction.X = value.X;
    m_direction.Y = value.Y;
    m_direction.Z = value.Z;
}

void glitch::scene::CParticleBoxEmitter::setBox(const glitch::core::aabbox3df &value)
{
    m_box.MinEdge.X = value.MinEdge.X;
    m_box.MinEdge.Y = value.MinEdge.Y;
    m_box.MinEdge.Z = value.MinEdge.Z;
    m_box.MaxEdge.X = value.MaxEdge.X;
    m_box.MaxEdge.Y = value.MaxEdge.Y;
    m_box.MaxEdge.Z = value.MaxEdge.Z;
}

void glitch::scene::CParticleBoxEmitter::setMaxStartColor(const glitch::video::SColor &value)
{
    m_maxStartColor = value;
}

void glitch::scene::CParticleBoxEmitter::setMinStartColor(const glitch::video::SColor &value)
{
    m_minStartColor = value;
}
