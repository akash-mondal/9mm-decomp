#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SVertexStream.h"

namespace glitch { namespace ps {
// size about 0xC (never allocated alone), from glitch::ps::PSGenericPositionBaker<glitch::ps::SParticle>
template<typename T0> struct PSGenericPositionBaker {
    HEADER_INLINE static void getPerParticlePosition(const glitch::ps::IParticleContext<T0> *, __gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >); // 0x2e03f6
    HEADER_INLINE void convertVertexPosition(__gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, glitch::core::SAllocator<T0> > >, unsigned int, unsigned int, const glitch::video::SVertexStream::SMapBuffer<glitch::core::vector3df> &); // 0x2e1eff

    static int SceneNodeWorldMat; // 0x51d2c8
    static glitch::core::matrix4 RotMat; // 0x598fc0
    static unsigned char SpinMat[96]; // 0x598f00
    static unsigned char Position[20]; // 0x598e8c

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
};
}}
