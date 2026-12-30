#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"

namespace glitch { namespace ps {
// size about 0x78 (never allocated alone), from glitch::ps::GNPSGenerationModel<glitch::ps::GNPSParticle>
template<typename T0> struct GNPSGenerationModel : glitch::ps::IParticleContext<T0> {
    virtual ~GNPSGenerationModel(); // slot +0x00
    virtual void initGenerationModel(); // slot +0x08 0x3cd6a8
    virtual float generateParticles(); // slot +0x0C 0x3cda5a

    GNPSGenerationModel(); // 0x3d13b6
};
}}
