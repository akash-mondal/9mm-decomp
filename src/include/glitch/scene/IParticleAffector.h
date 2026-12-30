#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttributeExchangingObject.h"

namespace glitch { namespace scene {
// size about 0x10 (never allocated alone)
struct IParticleAffector : virtual glitch::io::IAttributeExchangingObject {
    IParticleAffector() : m_enabled(true) {}
    HEADER_INLINE virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x348ba4
    HEADER_INLINE virtual ~IParticleAffector(); // slot +0x08 0x348ce0
    virtual void affect(unsigned int, glitch::scene::SParticle *, unsigned int) = 0; // slot +0x10
    HEADER_INLINE virtual void setEnabled(bool); // slot +0x14 0x348b8a
    HEADER_INLINE virtual bool getEnabled() const; // slot +0x18 0x348b98
    HEADER_INLINE virtual int deserializeAttributes(int, glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x1C 0x348baa
    virtual int getType() const = 0; // slot +0x20

    bool m_enabled; // +0x4
};
}}
SIZE_IS(glitch::scene::IParticleAffector, 0x10); // estimated
AT(glitch::scene::IParticleAffector, m_enabled, 0x4);
