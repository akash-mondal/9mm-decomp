#include "game/CFpsParticleRotationAffector.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"

const glitch::core::vector3df &CFpsParticleRotationAffector::getMaxSpeed() const
{
    return *&m_maxSpeed;
}

void CFpsParticleRotationAffector::setEndTimePercent(float value)
{
    m_endTimePercent = value;
}

float CFpsParticleRotationAffector::getStartTimePercent() const
{
    return m_startTimePercent;
}

float CFpsParticleRotationAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

const glitch::core::vector3df &CFpsParticleRotationAffector::getMinSpeed() const
{
    return *&m_minSpeed;
}

void CFpsParticleRotationAffector::setStartTimePercent(float value)
{
    m_startTimePercent = value;
}

const glitch::core::vector3df &CFpsParticleRotationAffector::getPivotPoint() const
{
    return m_pivotPoint;
}

int CFpsParticleRotationAffector::Deserialize(CMemoryStream &memoryStream)
{
    m_pivotPoint.X = memoryStream.ReadFloat();
    m_pivotPoint.Y = memoryStream.ReadFloat();
    m_pivotPoint.Z = memoryStream.ReadFloat();
    m_minSpeed.X = memoryStream.ReadFloat();
    m_minSpeed.Y = memoryStream.ReadFloat();
    m_minSpeed.Z = memoryStream.ReadFloat();
    m_maxSpeed.X = memoryStream.ReadFloat();
    m_maxSpeed.Y = memoryStream.ReadFloat();
    m_maxSpeed.Z = memoryStream.ReadFloat();
    m_startTimePercent = static_cast<float>(memoryStream.ReadInt()) / 1e+02f;
    int number = memoryStream.ReadInt();
    m_endTimePercent = static_cast<float>(number) / 1e+02f;
    return number;
}

void CFpsParticleRotationAffector::Serialize(CMemoryStream &memoryStream)
{
    memoryStream.WriteFloat(m_pivotPoint.X);
    memoryStream.WriteFloat(m_pivotPoint.Y);
    memoryStream.WriteFloat(m_pivotPoint.Z);
    memoryStream.WriteFloat(m_minSpeed.X);
    memoryStream.WriteFloat(m_minSpeed.Y);
    memoryStream.WriteFloat(m_minSpeed.Z);
    memoryStream.WriteFloat(m_maxSpeed.X);
    memoryStream.WriteFloat(m_maxSpeed.Y);
    memoryStream.WriteFloat(m_maxSpeed.Z);
    memoryStream.WriteInt(static_cast<int>(1e+02f * m_startTimePercent));
    memoryStream.WriteInt(static_cast<int>(1e+02f * m_endTimePercent));
}
