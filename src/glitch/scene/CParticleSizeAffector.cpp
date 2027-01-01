#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CParticleSizeAffector.h"
#include "glitch/io/IAttributes.h"
#include "glitch/os/Randomizer.h"
#include "glitch/scene/SParticle.h"
#include "glitch/scene/IParticleSizeAffector.h"



glitch::scene::IParticleSizeAffector::~IParticleSizeAffector()
{
}

float glitch::scene::CParticleSizeAffector::getFadeForTime() const
{
    return m_fadeForTime;
}

float glitch::scene::CParticleSizeAffector::getGrowForTime() const
{
    return m_growForTime;
}

float glitch::scene::CParticleSizeAffector::getVariation() const
{
    return m_variation;
}

float glitch::scene::CParticleSizeAffector::getTargetSize() const
{
    return m_targetSize;
}

void glitch::scene::CParticleSizeAffector::setFadeForTime(float value)
{
    m_fadeForTime = value;
}

void glitch::scene::CParticleSizeAffector::setGrowForTime(float value)
{
    m_growForTime = value;
}

void glitch::scene::CParticleSizeAffector::setVariation(float value)
{
    m_variation = value;
}

void glitch::scene::CParticleSizeAffector::setTargetSize(float value)
{
    m_targetSize = value;
}

int glitch::scene::IParticleSizeAffector::getType() const
{
    return 5;
}

namespace glitch {
namespace scene {
CParticleSizeAffector::CParticleSizeAffector(float targetSize, float variation, unsigned int growForTime, unsigned int fadeForTime)
    : m_targetSize(targetSize)
    , m_variation(variation)
    , m_growForTime(growForTime)
    , m_fadeForTime(fadeForTime)
{
}
}
}

namespace glitch {
namespace scene {
void CParticleSizeAffector::affect(unsigned int now, SParticle *particles, unsigned int count)
{
    if (m_enabled) {
        SParticle *p = particles;
        for (unsigned int i = 0; i != count; ++i, ++p) {
            if (p->m_unk_18 == now) {
                const float variation = m_variation;
                if (variation > 0.0f)
                    p->m_unk_38 = (os::Randomizer::rand() % static_cast<int>(variation * 100.0f)) / 100.0f;
                else
                    p->m_unk_38 = 0.0f;
            }

            const float size = m_targetSize + m_targetSize * p->m_unk_38 / -100.0f;
            p->m_unk_34 = size;

            if (m_growForTime > 0.0f) {
                const float age = now - p->m_unk_18;
                if (m_growForTime > age)
                    p->m_unk_34 = size * (age / m_growForTime);
            }
            if (m_fadeForTime > 0.0f) {
                const float remaining = p->m_unk_1C - now;
                if (m_fadeForTime > remaining) {
                    const float fade = remaining / m_fadeForTime;
                    p->m_unk_34 = size * fade;
                }
            }
        }
    }
}
}
}

namespace glitch {
namespace scene {
int CParticleSizeAffector::deserializeAttributes(int startIndex, io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    const char *name = in->getAttributeName(startIndex);
    if (!name || strcmp(name, "TargetSize"))
        return startIndex; // attribute not valid
    m_targetSize = in->getFloat(startIndex);
    ++startIndex;
    name = in->getAttributeName(startIndex);
    if (!name || strcmp(name, "Variation"))
        return startIndex; // attribute not valid
    m_variation = in->getFloat(startIndex);
    ++startIndex;
    name = in->getAttributeName(startIndex);
    if (!name || strcmp(name, "GrowForTime"))
        return startIndex; // attribute not valid
    m_growForTime = in->getFloat(startIndex);
    ++startIndex;
    name = in->getAttributeName(startIndex);
    if (!name || strcmp(name, "FadeForTime"))
        return startIndex; // attribute not valid
    m_fadeForTime = in->getFloat(startIndex);
    ++startIndex;
    return startIndex;
}
}
}

namespace glitch {
namespace scene {
void CParticleSizeAffector::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    out->addFloat("TargetSize", m_targetSize);
    out->addFloat("Variation", m_variation);
    out->addFloat("GrowForTime", m_growForTime);
    out->addFloat("FadeForTime", m_fadeForTime);
}
}
}
