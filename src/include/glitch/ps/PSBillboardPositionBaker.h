#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SVertexStream.h"

namespace glitch { namespace ps {
// size about 0x48 (never allocated alone), from glitch::ps::PSBillboardPositionBaker<glitch::ps::SParticle>
template<typename T0> struct PSBillboardPositionBaker {
    HEADER_INLINE static void convertVertexPosition(__gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, unsigned int, unsigned int, const glitch::video::SVertexStream::SMapBuffer<glitch::core::vector3df> &); // 0x2dfbda
    HEADER_INLINE static void getPerParticleSystemPosition(const glitch::ps::IParticleContext<T0> *, const glitch::core::matrix4 *); // 0x2e11aa
    static void getPerParticlePosition(const glitch::ps::IParticleContext<T0> *, __gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // 0x3c1d10

    static glitch::core::vector3df Pivot; // 0x598e18
    static glitch::core::vector3df Position[9]; // up, normal, half right, half up, four corners, last vertex // 0x598da0

};
}}
