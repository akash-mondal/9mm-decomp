#include "game/IFpsParticleAffector.h"
#include "functions.h"
#include "globals.h"

void IFpsParticleAffector::setEnabled(bool value)
{
    m_enabled = value;
}

bool IFpsParticleAffector::getEnabled() const
{
    return m_enabled;
}
