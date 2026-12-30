#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/ps/IParticleContext.h"
#include "glitch/ps/PSRandom.h"

namespace glitch { namespace ps {
// size about 0x6C (never allocated alone), from glitch::ps::IParticleSystem<glitch::ps::SParticle>
template<typename T0> struct IParticleSystem : virtual glitch::ps::IParticleContext<T0> {
    HEADER_INLINE virtual glitch::ps::PSRandom *getPRand(); // slot +0x00 0x2df9d0
    virtual ~IParticleSystem(); // slot +0x04
    virtual void init(); // slot +0x0C 0x2df898
    HEADER_INLINE virtual void update(float); // slot +0x10 0x2e6f12
    HEADER_INLINE virtual const glitch::core::matrix4 *getWorldMatrixPtr() const; // slot +0x14 0x2df88c
    HEADER_INLINE IParticleSystem() : m_pRand(123456789), m_unk_8(123456789), m_worldMatrixPtr(0) {}
    template<typename M0> int bindForce(typename M0::parameters_type &); // 0x2d3eee

    glitch::ps::PSRandom m_pRand; // +0x4
    int m_unk_8; // +0x8
    const glitch::core::matrix4 *m_worldMatrixPtr; // +0xC
};
}}
