#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttributeExchangingObject.h"

// size about 0x10 (never allocated alone)
struct IFpsParticleAffector : virtual glitch::io::IAttributeExchangingObject {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const {} // slot +0x00 0x1205b2
    HEADER_INLINE virtual ~IFpsParticleAffector(); // slot +0x08 0x12077e
    virtual void affect(unsigned int, unsigned int, CParticleArray &, unsigned int) = 0; // slot +0x10
    HEADER_INLINE virtual void setEnabled(bool); // slot +0x14 0x120598
    HEADER_INLINE virtual bool getEnabled() const; // slot +0x18 0x1205a6
    virtual bool deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) { return false; } // slot +0x1C 0x1205b8
    virtual int getType() const = 0; // slot +0x20
    virtual void Serialize(CMemoryStream &) = 0; // slot +0x24
    virtual int Deserialize(CMemoryStream &) = 0; // slot +0x28

    IFpsParticleAffector() : m_enabled(true) {}
    bool m_enabled; // +0x4
};
SIZE_IS(IFpsParticleAffector, 0x10); // estimated
AT(IFpsParticleAffector, m_enabled, 0x4);
