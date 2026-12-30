#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IFpsParticleEmitter.h"

// size about 0xC (never allocated alone)
struct IFpsParticleBoxEmitter : IFpsParticleEmitter {
    HEADER_INLINE virtual ~IFpsParticleBoxEmitter(); // slot +0x08 0x121b10
    HEADER_INLINE virtual int getType() const; // slot +0x6C 0x121668
    virtual void setBox(const glitch::core::aabbox3df &) = 0; // slot +0x7C
    virtual const glitch::core::aabbox3df &getBox() const = 0; // slot +0x80
};
SIZE_IS(IFpsParticleBoxEmitter, 0xC); // estimated
