// CFpsParticleSpinAffector_m1.cpp
#include "game/CFpsParticleSpinAffector.h"
#include "game/CParticleArray.h"
#include "glitch/os/Randomizer.h"

static inline unsigned int floatToUInt(float value)
{
    if (value <= 0.0f)
        return 0u;
    if (value >= 4294967296.0f)
        return 0xffffffffu;
    return static_cast<unsigned int>(value);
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

CFpsParticleSpinAffector::~CFpsParticleSpinAffector()
{
}
