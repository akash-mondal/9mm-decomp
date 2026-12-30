#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0x8 (never allocated alone)
struct IAttributeExchangingObject : virtual glitch::IReferenceCounted {
    HEADER_INLINE virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x2bb38
    HEADER_INLINE virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x2bb3e
    HEADER_INLINE virtual ~IAttributeExchangingObject() HEADER_EMPTY_BODY // slot +0x08 0x2c698
};
}}
SIZE_IS(glitch::io::IAttributeExchangingObject, 0xC); // virtual base IReferenceCounted
