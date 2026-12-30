#include "game/CFpsParticleSpinAffector.h"
#include "game/CMemoryStream.h"
#include "game/IFpsParticleAttractionAffector.h"
#include "game/IFpsParticleFadeOutAffector.h"
#include "game/IFpsParticleGravityAffector.h"
#include "game/IFpsParticleRotationAffector.h"
#include "game/IFpsParticleSizeAffector.h"
#include "game/IFpsParticleSpinAffector.h"
#include "game/CParticleArray.h"
#include "glitch/os/Randomizer.h"

inline int IFpsParticleSpinAffector::getType() const
{
    return 6;
}
static inline unsigned int floatToUInt(float value)
{
    if (value <= 0.0f)
        return 0u;
    if (value >= 4294967296.0f)
        return 0xffffffffu;
    return static_cast<unsigned int>(value);
}

float CFpsParticleSpinAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

float CFpsParticleSpinAffector::getStartTimePercent() const
{
    return m_startTimePercent;
}

int CFpsParticleSpinAffector::getMaxSpin() const
{
    return m_maxSpin;
}

int CFpsParticleSpinAffector::getMinSpin() const
{
    return m_minSpin;
}

void CFpsParticleSpinAffector::setEndTimePercent(float endTimePercent)
{
    m_endTimePercent = endTimePercent;
}

void CFpsParticleSpinAffector::setStartTimePercent(float startTimePercent)
{
    m_startTimePercent = startTimePercent;
}

void CFpsParticleSpinAffector::setMaxSpin(int maxSpin)
{
    m_maxSpin = maxSpin;
}

void CFpsParticleSpinAffector::setMinSpin(int minSpin)
{
    m_minSpin = minSpin;
}

CFpsParticleSpinAffector::CFpsParticleSpinAffector(int minSpin, int maxSpin, float startTimePercent, float endTimePercent)
    : m_minSpin(minSpin)
    , m_maxSpin(maxSpin)
    , m_startTimePercent(startTimePercent)
    , m_endTimePercent(endTimePercent)
{
}

void CFpsParticleSpinAffector::affect(unsigned int lastTime, unsigned int now, CParticleArray &particles, unsigned int count)
{
    if (!m_enabled)
        return;

    for (unsigned int i = 0; i != count; ++i) {
        unsigned char *particle = reinterpret_cast<unsigned char *>(&particles[i]);
        unsigned int startTime = *reinterpret_cast<unsigned int *>(particle + 0x24);
        unsigned int endTime = *reinterpret_cast<unsigned int *>(particle + 0x28);
        float startF = static_cast<float>(startTime);
        float lifeF = static_cast<float>(endTime - startTime);

        unsigned int effectStart = floatToUInt(lifeF * m_startTimePercent + startF);
        if (effectStart > now)
            continue;

        unsigned int effectEnd = floatToUInt(m_endTimePercent * lifeF + startF);
        if (now > effectEnd && lastTime >= effectEnd)
            continue;

        float &curAngle = *reinterpret_cast<float *>(particle + 0x40);
        float &spinAmount = *reinterpret_cast<float *>(particle + 0x44);
        float &initialAngle = *reinterpret_cast<float *>(particle + 0x48);

        if (now == effectStart || lastTime < effectStart) {
            spinAmount = static_cast<float>(m_minSpin);
            int delta = m_maxSpin - m_minSpin;
            if (delta != 0) {
                int r = (delta > 0)
                    ? (glitch::os::Randomizer::rand() % delta)
                    : -(glitch::os::Randomizer::rand() % delta);
                spinAmount = static_cast<float>(r) + static_cast<float>(m_minSpin);
            }
            spinAmount = 0.017453292519943295f * spinAmount;
            initialAngle = curAngle;
        }

        if (effectStart == effectEnd) {
            curAngle = spinAmount;
        } else if (effectStart < effectEnd) {
            unsigned int clampedNow = (effectEnd <= now) ? effectEnd : now;
            float t = static_cast<float>(clampedNow - effectStart) / static_cast<float>(effectEnd - effectStart);
            curAngle = t * spinAmount + initialAngle;
        }
    }
}

void CFpsParticleSpinAffector::Serialize(CMemoryStream &stream)
{
    stream.WriteInt(m_minSpin);
    stream.WriteInt(m_maxSpin);
    stream.WriteInt(static_cast<int>(100.0f * m_startTimePercent));
    stream.WriteInt(static_cast<int>(100.0f * m_endTimePercent));
}

int CFpsParticleSpinAffector::Deserialize(CMemoryStream &stream)
{
    m_minSpin = stream.ReadInt();
    m_maxSpin = stream.ReadInt();
    m_startTimePercent = static_cast<float>(stream.ReadInt()) / 100.0f;
    int endTimePercent = stream.ReadInt();
    m_endTimePercent = static_cast<float>(endTimePercent) / 100.0f;
    return endTimePercent;
}


CFpsParticleSpinAffector::~CFpsParticleSpinAffector()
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