#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttributeExchangingObject.h"

// size about 0xC (never allocated alone)
// base classes checked against the original vtables: do not change them
struct IFpsParticleEmitter : virtual glitch::io::IAttributeExchangingObject {
    HEADER_INLINE virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x12164c
    HEADER_INLINE virtual ~IFpsParticleEmitter(); // slot +0x08 0x121a0e
    virtual unsigned int emitt(unsigned int, unsigned int, CParticleArray &, glitch::video::E_ORIENTATION) = 0; // slot +0x10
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
    virtual void setMaxAngleDegreesXY(int) = 0; // slot +0x3C
    virtual void setMaxAngleDegreesYZ(int) = 0; // slot +0x40
    virtual void setMaxAngleDegreesXZ(int) = 0; // slot +0x44
    virtual void setInitialRotMin(int) = 0; // slot +0x48
    virtual void setInitialRotMax(int) = 0; // slot +0x4C
    virtual int getMaxAngleDegreesXY() const = 0; // slot +0x50
    virtual int getMaxAngleDegreesYZ() const = 0; // slot +0x54
    virtual int getMaxAngleDegreesXZ() const = 0; // slot +0x58
    virtual int getInitialRotMin() const = 0; // slot +0x5C
    virtual int getInitialRotMax() const = 0; // slot +0x60
    virtual glitch::core::vector3df getCenter() const = 0; // slot +0x64
    HEADER_INLINE virtual bool deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x68 0x121652
    HEADER_INLINE virtual int getType() const; // slot +0x6C 0x12165a
    HEADER_INLINE virtual void Reset(); // slot +0x70 0x121662
    virtual void Serialize(CMemoryStream &) = 0; // slot +0x74
    virtual void Deserialize(CMemoryStream &) = 0; // slot +0x78
};
SIZE_IS(IFpsParticleEmitter, 0xC); // estimated
