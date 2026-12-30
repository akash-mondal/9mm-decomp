#include "game/CFpsParticleSizeAffector.h"
#include "game/CMemoryStream.h"
#include "game/CParticleArray.h"
#include "glitch/os/Randomizer.h"

CFpsParticleSizeAffector::CFpsParticleSizeAffector(float targetWidth, float targetHeight, unsigned int variation, float startTimePercent, float endTimePercent)
    : m_targetWidth(targetWidth)
    , m_targetHeight(targetHeight)
    , m_variation(variation)
    , m_startTimePercent(startTimePercent)
    , m_endTimePercent(endTimePercent)
{
}

void CFpsParticleSizeAffector::affect(unsigned int lastTime, unsigned int now, CParticleArray &particles, unsigned int count)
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
            particle.m_startWidth = particle.m_width;
            particle.m_startHeight = particle.m_height;
            if (m_variation > 0) {
                const float variation = (glitch::os::Randomizer::rand() % (2 * m_variation) - m_variation) * 0.01f;
                particle.m_deltaWidth = m_targetWidth + m_targetWidth * variation - particle.m_startWidth;
                particle.m_deltaHeight = m_targetHeight + m_targetHeight * variation - particle.m_startHeight;
            } else {
                particle.m_deltaWidth = m_targetWidth - particle.m_startWidth;
                particle.m_deltaHeight = m_targetHeight - particle.m_startHeight;
            }
        }

        if (start == end) {
            particle.m_width = particle.m_startWidth + particle.m_deltaWidth;
            particle.m_height = particle.m_startHeight + particle.m_deltaHeight;
        } else if (start < end) {
            const float ratio = static_cast<float>((now < end ? now : end) - start) / static_cast<float>(end - start);
            particle.m_width = particle.m_startWidth + ratio * particle.m_deltaWidth;
            particle.m_height = particle.m_startHeight + ratio * particle.m_deltaHeight;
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
