#include "game/CFpsParticleAttractionAffector.h"
#include "game/CMemoryStream.h"
#include "game/CParticleArray.h"

int CFpsParticleAttractionAffector::Deserialize(CMemoryStream &stream)
{
    m_point.X = stream.ReadFloat();
    m_point.Y = stream.ReadFloat();
    m_point.Z = stream.ReadFloat();
    m_speed = stream.ReadFloat();
    m_attract = stream.ReadChar() == 1;
    m_affectX = stream.ReadChar() == 1;
    m_affectY = stream.ReadChar() == 1;
    m_affectZ = stream.ReadChar() == 1;
}

void CFpsParticleAttractionAffector::Serialize(CMemoryStream &stream)
{
    stream.WriteFloat(m_point.X);
    stream.WriteFloat(m_point.Y);
    stream.WriteFloat(m_point.Z);
    stream.WriteFloat(m_speed);
    stream.WriteChar(m_attract);
    stream.WriteChar(m_affectX);
    stream.WriteChar(m_affectY);
    stream.WriteChar(m_affectZ);
}

void CFpsParticleAttractionAffector::affect(unsigned int, unsigned int time, CParticleArray &particles, unsigned int particleCount)
{
    if (m_unk_1C == 0)
    {
        m_unk_1C = time;
        return;
    }

    float delta = static_cast<float>(time - m_unk_1C) / 1000.0f;
    m_unk_1C = time;
    if (!m_enabled)
        return;

    for (unsigned int i = 0; i != particleCount; ++i)
    {
        glitch::core::vector3df &particle = particles[i];
        glitch::core::vector3df offset(m_point.X - particle.X, m_point.Y - particle.Y, m_point.Z - particle.Z);
        glitch::core::vector3df &direction = offset.normalize();
        float strength = delta * m_speed;
        float x = strength * direction.X;
        float y = strength * direction.Y;
        float z = strength * direction.Z;
        if (!m_attract)
        {
            x = -x;
            y = -y;
            z = -z;
        }
        if (m_affectX)
            particle.X += x;
        if (m_affectY)
            particle.Y += y;
        if (m_affectZ)
            particle.Z += z;
    }
}

CFpsParticleAttractionAffector::CFpsParticleAttractionAffector(const glitch::core::vector3df &point, float speed, bool attract, bool affectX, bool affectY, bool affectZ)
    : m_point(point), m_speed(speed), m_affectX(affectX), m_affectY(affectY), m_affectZ(affectZ), m_attract(attract), m_unk_1C(0)
{
}

void CFpsParticleAttractionAffector::setSpeed(float speed)
{
    m_speed = speed;
}

void CFpsParticleAttractionAffector::setAttract(bool attract)
{
    m_attract = attract;
}

void CFpsParticleAttractionAffector::setAffectX(bool affectX)
{
    m_affectX = affectX;
}

void CFpsParticleAttractionAffector::setAffectY(bool affectY)
{
    m_affectY = affectY;
}

void CFpsParticleAttractionAffector::setAffectZ(bool affectZ)
{
    m_affectZ = affectZ;
}

const glitch::core::vector3df &CFpsParticleAttractionAffector::getPoint() const
{
    return m_point;
}

float CFpsParticleAttractionAffector::getSpeed() const
{
    return m_speed;
}

bool CFpsParticleAttractionAffector::getAttract() const
{
    return m_attract;
}

bool CFpsParticleAttractionAffector::getAffectX() const
{
    return m_affectX;
}

bool CFpsParticleAttractionAffector::getAffectY() const
{
    return m_affectY;
}

CFpsParticleAttractionAffector::~CFpsParticleAttractionAffector()
{
}
