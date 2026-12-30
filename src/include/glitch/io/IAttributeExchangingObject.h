#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0xC (never allocated alone)
struct IAttributeExchangingObject : virtual glitch::IReferenceCounted {
    virtual bool serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x2bb38
    virtual bool deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x2bb3e
    virtual ~IAttributeExchangingObject(); // slot +0x08 0x2c698
};
}}
SIZE_IS(glitch::io::IAttributeExchangingObject, 0xC); // estimated
