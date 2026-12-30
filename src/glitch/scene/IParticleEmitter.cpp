#include "glitch/scene/IParticleEmitter.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::IParticleEmitter::serializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions) const
{
}

int glitch::scene::IParticleEmitter::getType() const
{
    return 0;
}

int glitch::scene::IParticleEmitter::deserializeAttributes(int value, glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions)
{
    return 0;
}

glitch::scene::IParticleEmitter::~IParticleEmitter()
{
}
