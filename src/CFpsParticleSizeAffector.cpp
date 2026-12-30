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

float CFpsParticleSizeAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

float CFpsParticleSizeAffector::getStartTimePercent() const
{
    return m_startTimePercent;
}

int CFpsParticleSizeAffector::getVariation() const
{
    return m_variation;
}

float CFpsParticleSizeAffector::getTargetHeight() const
{
    return m_targetHeight;
}

float CFpsParticleSizeAffector::getTargetWidth() const
{
    return m_targetWidth;
}

void CFpsParticleSizeAffector::setEndTimePercent(float endTimePercent)
{
    m_endTimePercent = endTimePercent;
}

void CFpsParticleSizeAffector::setStartTimePercent(float startTimePercent)
{
    m_startTimePercent = startTimePercent;
}

void CFpsParticleSizeAffector::setVariation(int variation)
{
    m_variation = variation;
}

void CFpsParticleSizeAffector::setTargetHeight(float targetHeight)
{
    m_targetHeight = targetHeight;
}

void CFpsParticleSizeAffector::setTargetWidth(float targetWidth)
{
    m_targetWidth = targetWidth;
}

int IFpsParticleSizeAffector::getType() const
{
    return 5;
}

CFpsParticleSizeAffector::CFpsParticleSizeAffector(float targetWidth, float targetHeight, unsigned int variation, float startTimePercent, float endTimePercent)
    : IFpsParticleSizeAffector()
    , m_targetWidth(targetWidth)
    , m_targetHeight(targetHeight)
    , m_variation(variation)
    , m_startTimePercent(startTimePercent)
    , m_endTimePercent(endTimePercent)
{
    m_enabled = true;
}

// namespace
void CFpsParticleSizeAffector::affect(unsigned int lastTime, unsigned int now,
                                      CParticleArray &particlearray, unsigned int count)
{
    if (!m_enabled) {
        return;
    }

    for (unsigned int i = 0; i < count; ++i) {
        FpsParticle &particle = reinterpret_cast<FpsParticle &>(particlearray[i]);
        float startTimeF = static_cast<float>(particle.startTime);
        float lifeTimeF = static_cast<float>(particle.endTime - particle.startTime);

        unsigned int effectStart = FloatToUnsigned(startTimeF + lifeTimeF * m_startTimePercent);
        if (effectStart > now) {
            continue;
        }

        unsigned int effectEnd = FloatToUnsigned(startTimeF + lifeTimeF * m_endTimePercent);
        if (now > effectEnd && lastTime >= effectEnd) {
            continue;
        }

        if (now == effectStart || lastTime < effectStart) {
            particle.startWidth = particle.width;
            particle.startHeight = particle.height;

            if (m_variation > 0) {
                int r = glitch::os::Randomizer::rand();
                float factor = static_cast<float>((r % (m_variation * 2)) - m_variation) * 0.01f;
                particle.sizeDeltaWidth = (m_targetWidth + m_targetWidth * factor) - particle.startWidth;
                particle.sizeDeltaHeight = (m_targetHeight + m_targetHeight * factor) - particle.startHeight;
            } else {
                particle.sizeDeltaWidth = m_targetWidth - particle.startWidth;
                particle.sizeDeltaHeight = m_targetHeight - particle.startHeight;
            }
        }

        if (effectStart == effectEnd) {
            particle.width = particle.startWidth + particle.sizeDeltaWidth;
            particle.height = particle.startHeight + particle.sizeDeltaHeight;
        } else if (effectEnd > effectStart) {
            unsigned int clampedNow = (now <= effectEnd) ? now : effectEnd;
            float t = static_cast<float>(clampedNow - effectStart) /
                      static_cast<float>(effectEnd - effectStart);
            particle.width = particle.startWidth + t * particle.sizeDeltaWidth;
            particle.height = particle.startHeight + t * particle.sizeDeltaHeight;
        }
    }
}

void CFpsParticleSizeAffector::Serialize(CMemoryStream &stream)
{
    stream.WriteFloat(m_targetWidth);
    stream.WriteFloat(m_targetHeight);
    stream.WriteInt(m_variation);
    stream.WriteInt(static_cast<int>(100.0f * m_startTimePercent));
    stream.WriteInt(static_cast<int>(100.0f * m_endTimePercent));
}

int CFpsParticleSizeAffector::Deserialize(CMemoryStream &stream)
{
    m_targetWidth = stream.ReadFloat();
    m_targetHeight = stream.ReadFloat();
    m_variation = stream.ReadInt();
    m_startTimePercent = static_cast<float>(stream.ReadInt()) / 100.0f;
    int endTimePercent = stream.ReadInt();
    m_endTimePercent = static_cast<float>(endTimePercent) / 100.0f;
    return endTimePercent;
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