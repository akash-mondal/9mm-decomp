#include "game/CFpsParticleSpinAffector.h"
#include "game/CMemoryStream.h"

extern "C" void __cxa_pure_virtual()
{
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

void CFpsParticleSpinAffector::Serialize(CMemoryStream &stream)
{
    stream.WriteInt(m_minSpin);
    stream.WriteInt(m_maxSpin);
    stream.WriteInt(static_cast<int>(100.0f * m_startTimePercent));
    stream.WriteInt(static_cast<int>(100.0f * m_endTimePercent));
}

CFpsParticleSpinAffector::CFpsParticleSpinAffector(int minSpin, int maxSpin, float startTimePercent, float endTimePercent)
    : m_minSpin(minSpin)
    , m_maxSpin(maxSpin)
    , m_startTimePercent(startTimePercent)
    , m_endTimePercent(endTimePercent)
{
    m_enabled = true;
}

void CFpsParticleSpinAffector::setMinSpin(int minSpin)
{
    m_minSpin = minSpin;
}

void CFpsParticleSpinAffector::setMaxSpin(int maxSpin)
{
    m_maxSpin = maxSpin;
}

void CFpsParticleSpinAffector::setStartTimePercent(float startTimePercent)
{
    m_startTimePercent = startTimePercent;
}

void CFpsParticleSpinAffector::setEndTimePercent(float endTimePercent)
{
    m_endTimePercent = endTimePercent;
}

int CFpsParticleSpinAffector::getMinSpin() const
{
    return m_minSpin;
}

int CFpsParticleSpinAffector::getMaxSpin() const
{
    return m_maxSpin;
}

float CFpsParticleSpinAffector::getStartTimePercent() const
{
    return m_startTimePercent;
}

float CFpsParticleSpinAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

CFpsParticleSpinAffector::~CFpsParticleSpinAffector()
{
}
