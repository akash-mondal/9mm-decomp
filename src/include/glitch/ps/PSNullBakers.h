#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector2d.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SVertexStream.h"

namespace glitch { namespace ps {
// The bakers that leave the stream of the mesh as it is.
template<typename T0> struct PSNullColorBaker {
    enum { HAS_COLORS = false };

    struct Colors { // no stream to write
        void reset(const glitch::video::SVertexStream &, glitch::video::E_BUFFER_MAP_ACCESS) {}
    };

    static void getPerParticleColor(const glitch::ps::IParticleContext<T0> *, __gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >) {}
    static void convertVertexColor(unsigned int, const Colors &) {}
};

template<typename T0> struct PSGenericNormalBaker {
    static void getPerParticleSystemNormal(const glitch::ps::IParticleContext<T0> *, const glitch::core::matrix4 *) {}
    static void convertVertexNormal(unsigned int, const glitch::video::SVertexStream::SMapBuffer<glitch::core::vector3df> &) {}
};

template<typename T0> struct PSGenericTexCoordsBaker {
    static void getPerParticleTexCoords(const glitch::ps::IParticleContext<T0> *, __gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >) {}
    static void convertVertexTexCoords(unsigned int, unsigned int, const glitch::video::SVertexStream::SMapBuffer<glitch::core::vector2df> &) {}
};

struct PSNullShaderParametersBaker {
    static void getPerParticleSystemParameters(boost::intrusive_ptr<glitch::video::CMaterial>) {}
};
}}
