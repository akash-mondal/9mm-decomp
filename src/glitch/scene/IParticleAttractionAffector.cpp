#include "glitch/scene/IParticleAttractionAffector.h"
#include "functions.h"
#include "globals.h"

int glitch::scene::IParticleAttractionAffector::getType() const
{
    return 1;
}

glitch::scene::IParticleAttractionAffector::~IParticleAttractionAffector()
{
}
