#include "glitch/scene/CParticleSpinAffector.h"
#include "functions.h"
#include "globals.h"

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
