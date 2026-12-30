#include "game/CFpsParticleSizeAffector.h"
#include "game/CMemoryStream.h"

extern "C" void __cxa_pure_virtual()
{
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

void CFpsParticleSizeAffector::Serialize(CMemoryStream &stream)
{
    stream.WriteFloat(m_targetWidth);
    stream.WriteFloat(m_targetHeight);
    stream.WriteInt(m_variation);
    stream.WriteInt(static_cast<int>(100.0f * m_startTimePercent));
    stream.WriteInt(static_cast<int>(100.0f * m_endTimePercent));
}

CFpsParticleSizeAffector::CFpsParticleSizeAffector(float targetWidth, float targetHeight, unsigned int variation, float startTimePercent, float endTimePercent)
    : IFpsParticleSizeAffector()
    , m_targetWidth(targetWidth)
    , m_targetHeight(targetHeight)
    , m_variation(variation)
    , m_startTimePercent(startTimePercent)
    , m_endTimePercent(endTimePercent)
{
    m_enabled = true;
}

void CFpsParticleSizeAffector::setTargetWidth(float targetWidth)
{
    m_targetWidth = targetWidth;
}

void CFpsParticleSizeAffector::setTargetHeight(float targetHeight)
{
    m_targetHeight = targetHeight;
}

void CFpsParticleSizeAffector::setVariation(int variation)
{
    m_variation = variation;
}

void CFpsParticleSizeAffector::setStartTimePercent(float startTimePercent)
{
    m_startTimePercent = startTimePercent;
}

void CFpsParticleSizeAffector::setEndTimePercent(float endTimePercent)
{
    m_endTimePercent = endTimePercent;
}

float CFpsParticleSizeAffector::getTargetWidth() const
{
    return m_targetWidth;
}

float CFpsParticleSizeAffector::getTargetHeight() const
{
    return m_targetHeight;
}

int CFpsParticleSizeAffector::getVariation() const
{
    return m_variation;
}

float CFpsParticleSizeAffector::getStartTimePercent() const
{
    return m_startTimePercent;
}

float CFpsParticleSizeAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

CFpsParticleSizeAffector::~CFpsParticleSizeAffector()
{
}
