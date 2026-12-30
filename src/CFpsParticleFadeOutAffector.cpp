#include "game/CFpsParticleFadeOutAffector.h"
#include "game/CMemoryStream.h"
#include "game/IFpsParticleAttractionAffector.h"
#include "game/IFpsParticleFadeOutAffector.h"
#include "game/IFpsParticleGravityAffector.h"
#include "game/IFpsParticleRotationAffector.h"
#include "game/IFpsParticleSizeAffector.h"
#include "game/IFpsParticleSpinAffector.h"

#pragma GCC visibility push(default)

#pragma GCC visibility pop


float CFpsParticleFadeOutAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

float CFpsParticleFadeOutAffector::getStartTimePercent() const
{
    return m_startTimePercent;
}

const glitch::video::SColor &CFpsParticleFadeOutAffector::getTargetColor() const
{
    return m_targetColor;
}

void CFpsParticleFadeOutAffector::setEndTimePercent(float endTimePercent)
{
    m_endTimePercent = endTimePercent;
}

void CFpsParticleFadeOutAffector::setStartTimePercent(float startTimePercent)
{
    m_startTimePercent = startTimePercent;
}

void CFpsParticleFadeOutAffector::setTargetColor(const glitch::video::SColor &targetColor)
{
    m_targetColor = targetColor;
}

int IFpsParticleFadeOutAffector::getType() const
{
    return 2;
}

void CFpsParticleFadeOutAffector::affect(unsigned int, unsigned int, CParticleArray &, unsigned int)
{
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
    int color = stream.ReadInt();
    m_targetColor.Alpha = static_cast<unsigned char>(color >> 24);
    m_targetColor.Red = static_cast<unsigned char>(color >> 16);
    m_targetColor.Green = static_cast<unsigned char>(color >> 8);
    m_targetColor.Blue = static_cast<unsigned char>(color);
    m_startTimePercent = static_cast<float>(stream.ReadInt()) / 100.0f;
    int endTimePercent = stream.ReadInt();
    m_endTimePercent = static_cast<float>(endTimePercent) / 100.0f;
    return endTimePercent;
}

CFpsParticleFadeOutAffector::CFpsParticleFadeOutAffector(const glitch::video::SColor &targetColor, float startTimePercent, float endTimePercent)
    : m_targetColor(targetColor)
    , m_startTimePercent(startTimePercent)
    , m_endTimePercent(endTimePercent)
{
    m_enabled = true;
}


CFpsParticleFadeOutAffector::~CFpsParticleFadeOutAffector()
{
}

IFpsParticleAttractionAffector::~IFpsParticleAttractionAffector()
{
}

IFpsParticleFadeOutAffector::~IFpsParticleFadeOutAffector()
{
}

IFpsParticleGravityAffector::~IFpsParticleGravityAffector()
{
}

IFpsParticleRotationAffector::~IFpsParticleRotationAffector()
{
}

IFpsParticleSizeAffector::~IFpsParticleSizeAffector()
{
}

IFpsParticleSpinAffector::~IFpsParticleSpinAffector()
{
}

IFpsParticleAffector::~IFpsParticleAffector()
{
}