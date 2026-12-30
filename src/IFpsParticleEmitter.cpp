#include "game/IFpsParticleEmitter.h"

extern "C" void __cxa_pure_virtual()
{
}

void IFpsParticleEmitter::serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const
{
}

bool IFpsParticleEmitter::deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *)
{
    return false;
}

int IFpsParticleEmitter::getType() const
{
    return 0;
}

void IFpsParticleEmitter::Reset()
{
}

__attribute__((optnone)) IFpsParticleEmitter::~IFpsParticleEmitter()
{
}

