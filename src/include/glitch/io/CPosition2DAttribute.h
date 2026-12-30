#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CPosition2DAttribute : glitch::io::CNumbersAttribute {
    virtual ~CPosition2DAttribute(); // slot +0x00 0x326f66
    virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321c0a
    virtual const wchar_t *getTypeString() const; // slot +0x108 0x321c14
};
}}
SIZE_IS(glitch::io::CPosition2DAttribute, 0x30);
