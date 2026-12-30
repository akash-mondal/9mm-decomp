#include "glitch/scene/CParticleAttractionAffector.h"
#include "functions.h"
#include "globals.h"

bool glitch::scene::CParticleAttractionAffector::getAttract() const
{
    return m_attract;
}

const glitch::core::vector3df &glitch::scene::CParticleAttractionAffector::getPoint() const
{
    return *&m_point;
}

void glitch::scene::CParticleAttractionAffector::setAffectZ(bool value)
{
    m_affectZ = value;
}

bool glitch::scene::CParticleAttractionAffector::getAffectZ() const
{
    return m_affectZ;
}

bool glitch::scene::CParticleAttractionAffector::getAffectY() const
{
    return m_affectY;
}

bool glitch::scene::CParticleAttractionAffector::getAffectX() const
{
    return m_affectX;
}

float glitch::scene::CParticleAttractionAffector::getSpeed() const
{
    return m_speed;
}

void glitch::scene::CParticleAttractionAffector::setAffectY(bool value)
{
    m_affectY = value;
}

void glitch::scene::CParticleAttractionAffector::setAffectX(bool value)
{
    m_affectX = value;
}

void glitch::scene::CParticleAttractionAffector::setAttract(bool value)
{
    m_attract = value;
}

void glitch::scene::CParticleAttractionAffector::setSpeed(float value)
{
    m_speed = value;
}
