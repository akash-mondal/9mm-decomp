#include "game/IFpsParticleAttractionAffector.h"

extern "C" void __cxa_pure_virtual()
{
}

IFpsParticleAttractionAffector::~IFpsParticleAttractionAffector() = default;

int IFpsParticleAttractionAffector::getType() const
{
    return 1;
}
