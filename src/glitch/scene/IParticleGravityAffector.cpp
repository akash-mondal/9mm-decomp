#include "glitch/scene/IParticleGravityAffector.h"
#include "functions.h"
#include "globals.h"

int glitch::scene::IParticleGravityAffector::getType() const
{
    return 3;
}

glitch::scene::IParticleGravityAffector::~IParticleGravityAffector()
{
}
