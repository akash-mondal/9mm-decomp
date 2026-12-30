#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CRectAttribute : glitch::io::CNumbersAttribute {
    virtual ~CRectAttribute(); // slot +0x00 0x326fac
    virtual int getType() const; // slot +0x104 0x321c1e
    virtual int getTypeString() const; // slot +0x108 0x321c28
};
}}
SIZE_IS(glitch::io::CRectAttribute, 0x30);
