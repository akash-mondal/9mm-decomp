#include "game/CFpsParticleGravityAffector.h"
#include "game/CParticleArray.h"
#include "glitch/core/vector3d.h"

struct ParticleData
{
    char pad_0[0x18];
    glitch::core::vector3df m_gravity;
    unsigned int m_startTime;
    unsigned int m_endTime;
    char pad_2C[0x8];
    glitch::core::vector3df m_startGravity;
};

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

CFpsParticleGravityAffector::~CFpsParticleGravityAffector()
{
}
