#include "game/CFpsParticleAttractionAffector.h"
#include "game/CFpsParticleSizeAffector.h"
#include "game/CMemoryStream.h"
#include "game/IFpsParticleAttractionAffector.h"
#include "game/IFpsParticleFadeOutAffector.h"
#include "game/IFpsParticleGravityAffector.h"
#include "game/IFpsParticleRotationAffector.h"
#include "game/IFpsParticleSizeAffector.h"
#include "game/IFpsParticleSpinAffector.h"
#include "functions.h"
#include "globals.h"
#include "game/CParticleArray.h"
#include "glitch/os/Randomizer.h"
#include "game/IFpsParticleAffector.h"

namespace {

struct FpsParticle {
    char pad_0[0x24];
    unsigned int startTime;      // +0x24
    unsigned int endTime;        // +0x28
    char pad_2C[0x3C];
    float width;                 // +0x68
    float height;                // +0x6C
    float sizeDeltaWidth;        // +0x70
    float sizeDeltaHeight;       // +0x74
    float startWidth;            // +0x78
    float startHeight;           // +0x7C
};

static unsigned int FloatToUnsigned(float value)
{
    if (!(value > 0.0f)) {
        return 0u;
    }
    return static_cast<unsigned int>(value);
}

}

bool CFpsParticleAttractionAffector::getAffectZ() const
{
    return m_affectZ;
}

bool CFpsParticleAttractionAffector::getAffectY() const
{
    return m_affectY;
}

bool CFpsParticleAttractionAffector::getAffectX() const
{
    return m_affectX;
}

bool CFpsParticleAttractionAffector::getAttract() const
{
    return m_attract;
}

float CFpsParticleAttractionAffector::getSpeed() const
{
    return m_speed;
}

const glitch::core::vector3df &CFpsParticleAttractionAffector::getPoint() const
{
    return m_point;
}

void CFpsParticleAttractionAffector::setAffectZ(bool affectZ)
{
    m_affectZ = affectZ;
}

void CFpsParticleAttractionAffector::setAffectY(bool affectY)
{
    m_affectY = affectY;
}

void CFpsParticleAttractionAffector::setAffectX(bool affectX)
{
    m_affectX = affectX;
}

void CFpsParticleAttractionAffector::setAttract(bool attract)
{
    m_attract = attract;
}

void CFpsParticleAttractionAffector::setSpeed(float speed)
{
    m_speed = speed;
}

int IFpsParticleAttractionAffector::getType() const
{
    return 1;
}

bool IFpsParticleAffector::getEnabled() const
{
    return m_enabled;
}

void IFpsParticleAffector::setEnabled(bool value)
{
    m_enabled = value;
}

CFpsParticleAttractionAffector::CFpsParticleAttractionAffector(const glitch::core::vector3df &point, float speed, bool attract, bool affectX, bool affectY, bool affectZ)
    : m_point(point), m_speed(speed), m_affectX(affectX), m_affectY(affectY), m_affectZ(affectZ), m_attract(attract), m_unk_1C(0)
{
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


CFpsParticleAttractionAffector::~CFpsParticleAttractionAffector() = default;

CFpsParticleSizeAffector::~CFpsParticleSizeAffector()
{
}

IFpsParticleAttractionAffector::~IFpsParticleAttractionAffector()
{
}

IFpsParticleFadeOutAffector::~IFpsParticleFadeOutAffector()
{
}

IFpsParticleGravityAffector::~IFpsParticleGravityAffector()
{
}

IFpsParticleRotationAffector::~IFpsParticleRotationAffector()
{
}

IFpsParticleSizeAffector::~IFpsParticleSizeAffector()
{
}

IFpsParticleSpinAffector::~IFpsParticleSpinAffector()
{
}

IFpsParticleAffector::~IFpsParticleAffector()
{
}

