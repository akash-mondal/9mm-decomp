#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size not seen, from glitch::video::CParticleSystemBaker<glitch::ps::SParticle>
template<typename T0> struct CParticleSystemBaker {
    template<typename M0, typename M1, typename M2, typename M3, typename M4> void bake(const glitch::ps::IParticleContext<T0> *, const glitch::video::CVertexStreams *, glitch::video::CVertexStreams *, const glitch::core::matrix4 *, const boost::intrusive_ptr<glitch::video::CMaterial> &); // 0x2e22aa
};
}}
