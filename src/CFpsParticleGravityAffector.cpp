#include "game/CFpsParticleGravityAffector.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

void CFpsParticleGravityAffector::setEndTimePercent(float value)
{
    m_endTimePercent = value;
}

const glitch::core::vector3df &CFpsParticleGravityAffector::getGravity() const
{
    return *&m_gravity;
}

float CFpsParticleGravityAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

void CFpsParticleGravityAffector::setStartTimePercent(float value)
{
    m_startTimePercent = value;
}

float CFpsParticleGravityAffector::getStartTimePercent() const
{
    return m_startTimePercent;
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
