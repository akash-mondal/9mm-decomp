#include "game/CFpsParticleGravityAffector.h"
#include "game/CMemoryStream.h"
#include "game/CParticleArray.h"

void CFpsParticleGravityAffector::affect(unsigned int lastTime, unsigned int now, CParticleArray &particles, unsigned int count)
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
            particle.m_startDirection = particle.m_direction;

        if (start == end)
            particle.m_direction = m_gravity;
        else if (start < end)
            particle.m_direction = particle.m_startDirection + (m_gravity - particle.m_startDirection) * (static_cast<float>((now < end ? now : end) - start) / static_cast<float>(end - start));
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

CFpsParticleGravityAffector::CFpsParticleGravityAffector(const glitch::core::vector3df &gravity, float startTimePercent, float endTimePercent)
    : m_gravity(gravity), m_startTimePercent(startTimePercent), m_endTimePercent(endTimePercent)
{
}
