#include "game/CFpsParticleSpinAffector.h"
#include "game/CMemoryStream.h"
#include "game/CParticleArray.h"
#include "glitch/os/Randomizer.h"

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
        FpsParticle &particle = particles[i];
        const unsigned int start = static_cast<unsigned int>(particle.m_startTime + (particle.m_endTime - particle.m_startTime) * m_startTimePercent);
        const unsigned int end = static_cast<unsigned int>(particle.m_startTime + (particle.m_endTime - particle.m_startTime) * m_endTimePercent);
        if (now < start || (now > end && lastTime >= end))
            continue;

        if (now == start || lastTime < start) {
            particle.m_spin = m_minSpin;
            const int range = m_maxSpin - m_minSpin;
            if (range != 0)
                particle.m_spin += range > 0 ? glitch::os::Randomizer::rand() % range : -(glitch::os::Randomizer::rand() % range);
            particle.m_spin *= glitch::core::DEGTORAD;
            particle.m_startAngle = particle.m_angle;
        }

        if (start == end)
            particle.m_angle = particle.m_spin;
        else if (start < end)
            particle.m_angle = particle.m_startAngle + (static_cast<float>((now < end ? now : end) - start) / static_cast<float>(end - start)) * particle.m_spin;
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
