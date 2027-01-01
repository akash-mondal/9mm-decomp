#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SVertexStream.h"

namespace glitch { namespace ps {
// size about 0xC (never allocated alone), from glitch::ps::PSGenericPositionBaker<glitch::ps::SParticle>
template<typename T0> struct PSGenericPositionBaker {
    static void getPerParticleSystemPosition(const glitch::ps::IParticleContext<T0> *context, const glitch::core::matrix4 *) { SceneNodeWorldMat = context->getWorldMatrixPtr(); }
    HEADER_INLINE static void getPerParticlePosition(const glitch::ps::IParticleContext<T0> *, __gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // 0x2e03f6
    HEADER_INLINE static void convertVertexPosition(__gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, unsigned int, unsigned int, const glitch::video::SVertexStream::SMapBuffer<glitch::core::vector3df> &); // 0x2e1eff

    static const glitch::core::matrix4 *SceneNodeWorldMat; // 0x51d2c8
    static glitch::core::matrix4 RotMat; // 0x598fc0
    static glitch::core::matrix4 SpinMat; // 0x598f00
    static glitch::core::vector3df Position; // 0x598e8c

};
}}
