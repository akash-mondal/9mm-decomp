#include "glitch/scene/IParticleAffector.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::IParticleAffector::serializeAttributes(glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions) const
{
}

int glitch::scene::IParticleAffector::deserializeAttributes(int value, glitch::io::IAttributes *attributes, glitch::io::SAttributeReadWriteOptions *attributeReadWriteOptions)
{
    return 0;
}

void glitch::scene::IParticleAffector::setEnabled(bool value)
{
    m_enabled = value;
}

bool glitch::scene::IParticleAffector::getEnabled() const
{
    return m_enabled;
}

glitch::scene::IParticleAffector::~IParticleAffector()
{
}
