#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/video/SVertexStream.h"

namespace glitch { namespace ps {
// size not seen, from glitch::ps::PSBillboardNormalBaker<glitch::ps::SParticle>
template<typename T0> struct PSBillboardNormalBaker {
    static void getPerParticleSystemNormal(const glitch::ps::IParticleContext<T0> *, const glitch::core::matrix4 *view) { Normal = glitch::core::vector3df(-(*view)[2], -(*view)[6], -(*view)[10]); }
    static void convertVertexNormal(unsigned int vertex, const glitch::video::SVertexStream::SMapBuffer<glitch::core::vector3df> &normals) { normals[vertex] = Normal; }

    static glitch::core::vector3df Normal; // 0x598d0c
};
}}
