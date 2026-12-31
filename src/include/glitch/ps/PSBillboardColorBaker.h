#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace ps {
// size not seen, from glitch::ps::PSBillboardColorBaker<glitch::ps::SParticle>
template<typename T0> struct PSBillboardColorBaker {
    enum { HAS_COLORS = true };
    typedef glitch::video::SVertexStream::SMapBuffer<glitch::video::SColor> Colors;

    static void getPerParticleColor(const glitch::ps::IParticleContext<T0> *, __gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, glitch::core::SAllocator<T0> > > it) { Color = it->m_color; }
    static void convertVertexColor(unsigned int vertex, const glitch::video::SVertexStream::SMapBuffer<glitch::video::SColor> &colors) { colors[vertex] = Color; }

    static glitch::video::SColor Color; // 0x598ca4
};
}}
