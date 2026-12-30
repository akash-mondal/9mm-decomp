#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector2d.h"
#include "glitch/video/SVertexStream.h"

namespace glitch { namespace ps {
// size not seen, from glitch::ps::PSBillboardTexCoordsBaker<glitch::ps::SParticle>
template<typename T0> struct PSBillboardTexCoordsBaker {
    static void getPerParticleTexCoords(const glitch::ps::IParticleContext<T0> *, __gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // 0x3c1cc6
    static void convertVertexTexCoords(unsigned int vertex, unsigned int index, const glitch::video::SVertexStream::SMapBuffer<glitch::core::vector2df> &texCoords) { texCoords[vertex] = TexCoords[index]; }

    static glitch::core::vector2df TexCoords[4]; // 0x598cc0
};
}}
