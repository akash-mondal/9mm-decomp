#include "game/CFpsParticleFadeOutAffector.h"
#include "game/CMemoryStream.h"
#include "game/CParticleArray.h"

void CFpsParticleFadeOutAffector::affect(unsigned int lastTime, unsigned int now, CParticleArray &particles, unsigned int count)
{
    if (!m_enabled)
        return;

    for (unsigned int i = 0; i != count; ++i) {
        FpsParticle &particle = particles[i];
        const unsigned int start = static_cast<unsigned int>(particle.m_startTime + (particle.m_endTime - particle.m_startTime) * m_startTimePercent);
        const unsigned int end = static_cast<unsigned int>(particle.m_startTime + (particle.m_endTime - particle.m_startTime) * m_endTimePercent);
        if (now < start || (now > end && lastTime >= end))
            continue;

        if (now == start || lastTime < start)
            particle.m_startColor = particle.m_color;

        if (start == end)
            particle.m_color = m_targetColor;
        else if (start < end)
            particle.m_color = particle.m_startColor.getInterpolated(m_targetColor, 1.0f - static_cast<float>((now < end ? now : end) - start) / static_cast<float>(end - start));
    }
}

void CFpsParticleFadeOutAffector::Serialize(CMemoryStream &stream)
{
    stream.WriteInt(static_cast<int>((static_cast<unsigned int>(m_targetColor.Alpha) << 24) |
        (static_cast<unsigned int>(m_targetColor.Red) << 16) |
        (static_cast<unsigned int>(m_targetColor.Green) << 8) |
        m_targetColor.Blue));
    stream.WriteInt(static_cast<int>(100.0f * m_startTimePercent));
    stream.WriteInt(static_cast<int>(100.0f * m_endTimePercent));
}

int CFpsParticleFadeOutAffector::Deserialize(CMemoryStream &stream)
{
    const int color = stream.ReadInt();
    m_targetColor.Alpha = color >> 24;
    m_targetColor.Red = (color & 0xff0000) >> 16;
    m_targetColor.Green = (color & 0xff00) >> 8;
    m_targetColor.Blue = color & 0xff;
    m_startTimePercent = stream.ReadInt() / 100.0f;
    m_endTimePercent = stream.ReadInt() / 100.0f;
}

CFpsParticleFadeOutAffector::CFpsParticleFadeOutAffector(const glitch::video::SColor &targetColor, float startTimePercent, float endTimePercent)
    : m_targetColor(targetColor), m_startTimePercent(startTimePercent), m_endTimePercent(endTimePercent)
{
}
