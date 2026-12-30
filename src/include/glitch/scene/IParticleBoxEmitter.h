#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IParticleEmitter.h"

namespace glitch { namespace scene {
// size about 0xC (never allocated alone)
struct IParticleBoxEmitter : glitch::scene::IParticleEmitter {
    HEADER_INLINE virtual ~IParticleBoxEmitter(); // slot +0x08 0x344476
    HEADER_INLINE virtual int getType() const; // slot +0x40 0x3442c4
    virtual void setBox(const glitch::core::aabbox3df &) = 0; // slot +0x44
    virtual const glitch::core::aabbox3df &getBox() const = 0; // slot +0x48
};
}}
SIZE_IS(glitch::scene::IParticleBoxEmitter, 0xC); // estimated
