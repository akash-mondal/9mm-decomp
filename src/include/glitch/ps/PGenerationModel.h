#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x70 (never allocated alone), from glitch::ps::PGenerationModel<glitch::ps::SParticle>
template<typename T0> struct PGenerationModel : glitch::ps::IParticleContext<T0> {
    virtual ~PGenerationModel(); // slot +0x00
    virtual void initGenerationModel(); // slot +0x08 0x2e73e0
    virtual float generateParticles(); // slot +0x0C 0x2e6e1e

    PGenerationModel(); // 0x2e55f2
};
}}
