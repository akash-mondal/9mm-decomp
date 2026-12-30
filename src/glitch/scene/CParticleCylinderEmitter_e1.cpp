#include "glitch/scene/CParticleCylinderEmitter.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/SColor.h"

const glitch::core::vector3df &glitch::scene::CParticleCylinderEmitter::getDirection() const
{
    return *&m_direction;
}

bool glitch::scene::CParticleCylinderEmitter::getOutlineOnly() const
{
    return m_outlineOnly;
}

const glitch::core::vector3df &glitch::scene::CParticleCylinderEmitter::getNormal() const
{
    return *&m_normal;
}

float glitch::scene::CParticleCylinderEmitter::getRadius() const
{
    return m_radius;
}

void glitch::scene::CParticleCylinderEmitter::setMinParticlesPerSecond(unsigned int value)
{
    m_minParticlesPerSecond = value;
}

float glitch::scene::CParticleCylinderEmitter::getLength() const
{
    return m_length;
}

const glitch::core::vector3df &glitch::scene::CParticleCylinderEmitter::getCenter() const
{
    return m_center;
}

void glitch::scene::CParticleCylinderEmitter::setMaxParticlesPerSecond(unsigned int value)
{
    m_maxParticlesPerSecond = value;
}

void glitch::scene::CParticleCylinderEmitter::setOutlineOnly(bool value)
{
    m_outlineOnly = value;
}

void glitch::scene::CParticleCylinderEmitter::setLength(float value)
{
    m_length = value;
}

void glitch::scene::CParticleCylinderEmitter::setRadius(float value)
{
    m_radius = value;
}

void glitch::scene::CParticleCylinderEmitter::setCenter(const glitch::core::vector3df &value)
{
    m_center.X = value.X;
    m_center.Y = value.Y;
    m_center.Z = value.Z;
}

void glitch::scene::CParticleCylinderEmitter::setNormal(const glitch::core::vector3df &value)
{
    m_normal.X = value.X;
    m_normal.Y = value.Y;
    m_normal.Z = value.Z;
}

void glitch::scene::CParticleCylinderEmitter::setDirection(const glitch::core::vector3df &value)
{
    m_direction.X = value.X;
    m_direction.Y = value.Y;
    m_direction.Z = value.Z;
}

void glitch::scene::CParticleCylinderEmitter::setMaxStartColor(const glitch::video::SColor &value)
{
    m_maxStartColor = value;
}

void glitch::scene::CParticleCylinderEmitter::setMinStartColor(const glitch::video::SColor &value)
{
    m_minStartColor = value;
}
