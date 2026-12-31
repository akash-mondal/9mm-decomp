// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CParticleSpinAffector.h"
#include "glitch/io/IAttributes.h"
#include "glitch/os/Randomizer.h"
#include "glitch/scene/SParticle.h"


float glitch::scene::CParticleSpinAffector::getVariation() const
{
    return m_variation;
}

void glitch::scene::CParticleSpinAffector::setVariation(float value)
{
    m_variation = value;
}

float glitch::scene::CParticleSpinAffector::getSpinTime() const
{
    float amount = static_cast<float>(m_unk_8);
    return amount;
}

namespace glitch { namespace scene {

void CParticleSpinAffector::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    out->addFloat("SpinTime", m_unk_8);
    out->addFloat("Variation", m_variation);
}

int CParticleSpinAffector::deserializeAttributes(int startIndex, io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    const char *name = in->getAttributeName(startIndex);
    if (!name || strcmp(name, "SpinTime"))
        return startIndex; // attribute not valid
    m_unk_8 = in->getFloat(startIndex);
    ++startIndex;
    name = in->getAttributeName(startIndex);
    if (!name || strcmp(name, "Variation"))
        return startIndex; // attribute not valid
    m_variation = in->getFloat(startIndex);
    ++startIndex;
    return startIndex;
}

static const unsigned int DEFAULT_SPIN_TIME = 1000; // milliseconds

CParticleSpinAffector::CParticleSpinAffector(unsigned int spinTime, float variation)
    : m_variation(variation)
{
    m_unk_8 = spinTime ? spinTime : DEFAULT_SPIN_TIME;
}

void CParticleSpinAffector::setSpinTime(float value)
{
    m_unk_8 = static_cast<unsigned int>(value);
}

void CParticleSpinAffector::affect(unsigned int now, SParticle *particles, unsigned int count)
{
    if (m_enabled) {
        for (unsigned int i = 0; i != count; ++i) {
            SParticle *p = particles + i;
            if (p->m_unk_18 == now) {
                const float variation = m_variation;
                if (variation > 0.0f)
                    p->m_unk_40 = (os::Randomizer::rand() % static_cast<int>(variation * 100.0f)) / 100.0f;
                else
                    p->m_unk_40 = 0.0f;
            }

            p->m_unk_3C = 0.0f;
            const unsigned int startTime = p->m_unk_18;
            const float spinTime = m_unk_8;
            const float adj = spinTime * p->m_unk_40 / -100.0f;
            const int period = static_cast<int>(spinTime + adj);
            if (period > 0) {
                const int elapsed = now - startTime;
                p->m_unk_3C = static_cast<float>(elapsed % period) / static_cast<float>(period) * core::PI * 2.0f;
            }
        }
    }
}

DEFINED_IN_HEADER(CParticleSpinAffector::~CParticleSpinAffector()
{
})

}}
