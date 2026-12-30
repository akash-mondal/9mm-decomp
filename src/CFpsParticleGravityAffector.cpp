#include "game/CFpsParticleGravityAffector.h"
#include "game/CParticleArray.h"
#include "glitch/core/vector3d.h"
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
#include "glitch/os/Randomizer.h"

struct ParticleData
{
    char pad_0[0x18];
    glitch::core::vector3df m_gravity;
    unsigned int m_startTime;
    unsigned int m_endTime;
    char pad_2C[0x8];
    glitch::core::vector3df m_startGravity;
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

const glitch::core::vector3df &CFpsParticleGravityAffector::getGravity() const
{
    return *&m_gravity;
}

float CFpsParticleGravityAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

float CFpsParticleGravityAffector::getStartTimePercent() const
{
    return m_startTimePercent;
}

void CFpsParticleGravityAffector::setEndTimePercent(float value)
{
    m_endTimePercent = value;
}

void CFpsParticleGravityAffector::setStartTimePercent(float value)
{
    m_startTimePercent = value;
}

int IFpsParticleGravityAffector::getType() const
{
    return 3;
}

void CFpsParticleGravityAffector::affect(unsigned int lastTime, unsigned int now, CParticleArray &particles, unsigned int count)
{
    if (!m_enabled)
        return;

    for (unsigned int i = 0; i < count; ++i)
    {
        ParticleData &p = reinterpret_cast<ParticleData &>(particles[i]);
        float lifeTime = static_cast<float>(p.m_endTime - p.m_startTime);
        float startTimeF = static_cast<float>(p.m_startTime);

        float startF = startTimeF + lifeTime * m_startTimePercent;
        if (startF <= 0.0f)
            startF = 0.0f;
        unsigned int start = static_cast<unsigned int>(startF);
        if (start > now)
            continue;

        float endF = startTimeF + m_endTimePercent * lifeTime;
        if (endF <= 0.0f)
            endF = 0.0f;
        unsigned int end = static_cast<unsigned int>(endF);
        if (now > end && lastTime >= end)
            continue;

        if (now == start || lastTime < start)
            p.m_startGravity = p.m_gravity;

        if (start == end)
        {
            p.m_gravity = m_gravity;
        }
        else if (start < end)
        {
            unsigned int clampedNow = (end <= now) ? end : now;
            float t = static_cast<float>(clampedNow - start) / static_cast<float>(end - start);
            p.m_gravity.X = p.m_startGravity.X + t * (m_gravity.X - p.m_startGravity.X);
            p.m_gravity.Y = p.m_startGravity.Y + t * (m_gravity.Y - p.m_startGravity.Y);
            p.m_gravity.Z = p.m_startGravity.Z + t * (m_gravity.Z - p.m_startGravity.Z);
        }
    }
}

void CFpsParticleGravityAffector::Serialize(CMemoryStream &memoryStream)
{
    memoryStream.WriteFloat(m_gravity.X);
    memoryStream.WriteFloat(m_gravity.Y);
    memoryStream.WriteFloat(m_gravity.Z);
    memoryStream.WriteInt(static_cast<int>(1e+02f * m_startTimePercent));
    memoryStream.WriteInt(static_cast<int>(1e+02f * m_endTimePercent));
}

int CFpsParticleGravityAffector::Deserialize(CMemoryStream &memoryStream)
{
    m_gravity.X = memoryStream.ReadFloat();
    m_gravity.Y = memoryStream.ReadFloat();
    m_gravity.Z = memoryStream.ReadFloat();
    m_startTimePercent = static_cast<float>(memoryStream.ReadInt()) / 1e+02f;
    int number = memoryStream.ReadInt();
    m_endTimePercent = static_cast<float>(number) / 1e+02f;
    return number;
}


CFpsParticleGravityAffector::~CFpsParticleGravityAffector()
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

