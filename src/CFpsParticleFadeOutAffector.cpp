#include "game/CFpsParticleFadeOutAffector.h"
#include "game/CMemoryStream.h"

extern "C" void __cxa_pure_virtual()
{
}

extern char g_0052619c[];
extern char g_005261f0[];

CFpsParticleFadeOutAffector::CFpsParticleFadeOutAffector(const glitch::video::SColor &targetColor, float startTimePercent, float endTimePercent)
    : IFpsParticleFadeOutAffector()
    , m_targetColor(targetColor)
    , m_startTimePercent(startTimePercent)
    , m_endTimePercent(endTimePercent)
{
    *reinterpret_cast<void **>(this) = g_0052619c;
    *reinterpret_cast<void **>(static_cast<glitch::io::IAttributeExchangingObject *>(this)) = g_005261f0;
}

int CFpsParticleFadeOutAffector::Deserialize(CMemoryStream &stream)
{
    int color = stream.ReadInt();
    m_targetColor.c[3] = static_cast<unsigned char>(color >> 24);
    m_targetColor.c[0] = static_cast<unsigned char>(color >> 16);
    m_targetColor.c[1] = static_cast<unsigned char>(color >> 8);
    m_targetColor.c[2] = static_cast<unsigned char>(color);
    m_startTimePercent = static_cast<float>(stream.ReadInt()) / 100.0f;
    int endTimePercent = stream.ReadInt();
    m_endTimePercent = static_cast<float>(endTimePercent) / 100.0f;
    return endTimePercent;
}

void CFpsParticleFadeOutAffector::Serialize(CMemoryStream &stream)
{
    stream.WriteInt(static_cast<int>((static_cast<unsigned int>(m_targetColor.c[3]) << 24) |
        (static_cast<unsigned int>(m_targetColor.c[0]) << 16) |
        (static_cast<unsigned int>(m_targetColor.c[1]) << 8) |
        m_targetColor.c[2]));
    stream.WriteInt(static_cast<int>(100.0f * m_startTimePercent));
    stream.WriteInt(static_cast<int>(100.0f * m_endTimePercent));
}

void CFpsParticleFadeOutAffector::affect(unsigned int, unsigned int, CParticleArray &, unsigned int)
{
}

void CFpsParticleFadeOutAffector::setTargetColor(const glitch::video::SColor &targetColor)
{
    m_targetColor = targetColor;
}

void CFpsParticleFadeOutAffector::setStartTimePercent(float startTimePercent)
{
    m_startTimePercent = startTimePercent;
}

void CFpsParticleFadeOutAffector::setEndTimePercent(float endTimePercent)
{
    m_endTimePercent = endTimePercent;
}

const glitch::video::SColor &CFpsParticleFadeOutAffector::getTargetColor() const
{
    return m_targetColor;
}

float CFpsParticleFadeOutAffector::getStartTimePercent() const
{
    return m_startTimePercent;
}

float CFpsParticleFadeOutAffector::getEndTimePercent() const
{
    return m_endTimePercent;
}

CFpsParticleFadeOutAffector::~CFpsParticleFadeOutAffector()
{
    *reinterpret_cast<void **>(this) = g_0052619c;
}
