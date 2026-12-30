#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttributeExchangingObject.h"

namespace glitch { namespace scene {
// size about 0xC (never allocated alone)
struct IParticleEmitter : virtual glitch::io::IAttributeExchangingObject {
    HEADER_INLINE virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x348098
    HEADER_INLINE virtual ~IParticleEmitter(); // slot +0x08 0x34865a
    virtual int emitt(unsigned int, unsigned int, glitch::scene::SParticle *&) = 0; // slot +0x10
    virtual void setDirection(const glitch::core::vector3df &) = 0; // slot +0x14
    virtual void setMinParticlesPerSecond(unsigned int) = 0; // slot +0x18
    virtual void setMaxParticlesPerSecond(unsigned int) = 0; // slot +0x1C
    virtual void setMinStartColor(const glitch::video::SColor &) = 0; // slot +0x20
    virtual void setMaxStartColor(const glitch::video::SColor &) = 0; // slot +0x24
    virtual const glitch::core::vector3df &getDirection() const = 0; // slot +0x28
    virtual unsigned int getMinParticlesPerSecond() const = 0; // slot +0x2C
    virtual unsigned int getMaxParticlesPerSecond() const = 0; // slot +0x30
    virtual const glitch::video::SColor &getMinStartColor() const = 0; // slot +0x34
    virtual const glitch::video::SColor &getMaxStartColor() const = 0; // slot +0x38
    HEADER_INLINE virtual int deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x3C 0x34809e
    HEADER_INLINE virtual int getType() const; // slot +0x40 0x3480a6
};
}}
SIZE_IS(glitch::scene::IParticleEmitter, 0xC); // estimated
