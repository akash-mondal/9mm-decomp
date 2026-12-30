#include "game/CFpsParticleRotationAffector.h"
#include "game/CParticleArray.h"
#include "game/CFpsParticleBoxEmitter.h"
#include "game/IFpsParticleSystemSceneNode.h"
#include "glitch/core/vector3d.h"
#include "glitch/os/Randomizer.h"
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

AT(CFpsParticleRotationAffector, m_enabled, 0x4);
AT(CFpsParticleRotationAffector, m_fpsParticleSystemSceneNode, 0x8);
struct ParticleData
{
    char pad_0[0x24];
    unsigned int m_startTime;
    unsigned int m_endTime;
    char pad_2C[0x24];
    glitch::core::vector3df m_rotation;
    glitch::core::vector3df m_rotationOffset;
    char pad_68[0x1C];
};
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

float CFpsParticleRotationAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

float CFpsParticleRotationAffector::getStartTimePercent() const
{
    return m_startTimePercent;
}

const glitch::core::vector3df &CFpsParticleRotationAffector::getMaxSpeed() const
{
    return *&m_maxSpeed;
}

const glitch::core::vector3df &CFpsParticleRotationAffector::getMinSpeed() const
{
    return *&m_minSpeed;
}

const glitch::core::vector3df &CFpsParticleRotationAffector::getPivotPoint() const
{
    return m_pivotPoint;
}

void CFpsParticleRotationAffector::setEndTimePercent(float value)
{
    m_endTimePercent = value;
}

void CFpsParticleRotationAffector::setStartTimePercent(float value)
{
    m_startTimePercent = value;
}

int IFpsParticleRotationAffector::getType() const
{
    return 4;
}

void CFpsParticleRotationAffector::affect(unsigned int lastTime, unsigned int now, CParticleArray &particles, unsigned int count)
{
    if (m_unk_44 == 0)
    {
        m_unk_44 = now;
        return;
    }
    m_unk_44 = now;
    if (!m_enabled)
        return;

    glitch::core::vector3df rotationRange(
        m_maxSpeed.X - m_minSpeed.X,
        m_maxSpeed.Y - m_minSpeed.Y,
        m_maxSpeed.Z - m_minSpeed.Z);
    glitch::core::vector3df pivot = m_pivotPoint;
    if (count != 0 && m_fpsParticleSystemSceneNode && m_fpsParticleSystemSceneNode->getEmitter())
    {
        glitch::core::vector3df center = m_fpsParticleSystemSceneNode->getEmitter()->getCenter();
        pivot.X += center.X;
        pivot.Y += center.Y;
        pivot.Z += center.Z;
    }

    glitch::core::vector3df rotation(0.0f, 0.0f, 0.0f);
    for (unsigned int i = 0; i != count; ++i)
    {
        ParticleData &particle = reinterpret_cast<ParticleData &>(particles[i]);
        float startTime = static_cast<float>(particle.m_startTime);
        float lifeTime = static_cast<float>(particle.m_endTime - particle.m_startTime);

        float startValue = startTime + lifeTime * m_startTimePercent;
        if (startValue <= 0.0f)
            startValue = 0.0f;
        unsigned int start = static_cast<unsigned int>(startValue);
        if (now < start)
            continue;

        float endValue = startTime + m_endTimePercent * lifeTime;
        if (endValue <= 0.0f)
            endValue = 0.0f;
        unsigned int end = static_cast<unsigned int>(endValue);
        if (now > end && lastTime >= end)
            continue;

        if (now == start || lastTime < start)
        {
            particle.m_rotationOffset = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
            particle.m_rotation = m_minSpeed;

            if (rotationRange.X != 0.0f)
            {
                if (rotationRange.X > 0.0f)
                    particle.m_rotation.X += static_cast<float>(glitch::os::Randomizer::rand() % static_cast<int>(rotationRange.X));
                else
                    particle.m_rotation.X -= static_cast<float>(glitch::os::Randomizer::rand() % static_cast<int>(rotationRange.X));
            }
            if (rotationRange.Y != 0.0f)
            {
                if (rotationRange.Y > 0.0f)
                    particle.m_rotation.Y += static_cast<float>(glitch::os::Randomizer::rand() % static_cast<int>(rotationRange.Y));
                else
                    particle.m_rotation.Y -= static_cast<float>(glitch::os::Randomizer::rand() % static_cast<int>(rotationRange.Y));
            }
            if (rotationRange.Z != 0.0f)
            {
                if (rotationRange.Z > 0.0f)
                    particle.m_rotation.Z += static_cast<float>(glitch::os::Randomizer::rand() % static_cast<int>(rotationRange.Z));
                else
                    particle.m_rotation.Z -= static_cast<float>(glitch::os::Randomizer::rand() % static_cast<int>(rotationRange.Z));
            }
            rotation = particle.m_rotation;
        }

        if (start == end)
        {
            rotation = particle.m_rotation;
        }
        else if (start < end)
        {
            unsigned int time = (end <= now) ? end : now;
            float ratio = static_cast<float>(time - start) / static_cast<float>(end - start);
            rotation.X = ratio * particle.m_rotation.X;
            rotation.Y = ratio * particle.m_rotation.Y;
            rotation.Z = ratio * particle.m_rotation.Z;
        }

        glitch::core::vector3df delta(
            rotation.X - particle.m_rotationOffset.X,
            rotation.Y - particle.m_rotationOffset.Y,
            rotation.Z - particle.m_rotationOffset.Z);
        particle.m_rotationOffset.X += delta.X;
        particle.m_rotationOffset.Y += delta.Y;
        particle.m_rotationOffset.Z += delta.Z;

        if (delta.X != 0.0f)
            particle.m_rotation.rotateYZBy(delta.X, pivot);
        if (delta.Y != 0.0f)
            particle.m_rotation.rotateXZBy(delta.Y, pivot);
        if (delta.Z != 0.0f)
            particle.m_rotation.rotateXYBy(delta.Z, pivot);
    }
}

void CFpsParticleRotationAffector::Serialize(CMemoryStream &memoryStream)
{
    memoryStream.WriteFloat(m_pivotPoint.X);
    memoryStream.WriteFloat(m_pivotPoint.Y);
    memoryStream.WriteFloat(m_pivotPoint.Z);
    memoryStream.WriteFloat(m_minSpeed.X);
    memoryStream.WriteFloat(m_minSpeed.Y);
    memoryStream.WriteFloat(m_minSpeed.Z);
    memoryStream.WriteFloat(m_maxSpeed.X);
    memoryStream.WriteFloat(m_maxSpeed.Y);
    memoryStream.WriteFloat(m_maxSpeed.Z);
    memoryStream.WriteInt(static_cast<int>(1e+02f * m_startTimePercent));
    memoryStream.WriteInt(static_cast<int>(1e+02f * m_endTimePercent));
}

int CFpsParticleRotationAffector::Deserialize(CMemoryStream &memoryStream)
{
    m_pivotPoint.X = memoryStream.ReadFloat();
    m_pivotPoint.Y = memoryStream.ReadFloat();
    m_pivotPoint.Z = memoryStream.ReadFloat();
    m_minSpeed.X = memoryStream.ReadFloat();
    m_minSpeed.Y = memoryStream.ReadFloat();
    m_minSpeed.Z = memoryStream.ReadFloat();
    m_maxSpeed.X = memoryStream.ReadFloat();
    m_maxSpeed.Y = memoryStream.ReadFloat();
    m_maxSpeed.Z = memoryStream.ReadFloat();
    m_startTimePercent = static_cast<float>(memoryStream.ReadInt()) / 1e+02f;
    int number = memoryStream.ReadInt();
    m_endTimePercent = static_cast<float>(number) / 1e+02f;
    return number;
}


CFpsParticleRotationAffector::~CFpsParticleRotationAffector()
{
}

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