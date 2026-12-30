#include "game/CFpsParticleSizeAffector.h"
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

} // namespace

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

CFpsParticleSizeAffector::~CFpsParticleSizeAffector()
{
}
