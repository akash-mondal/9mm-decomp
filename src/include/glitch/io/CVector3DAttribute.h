#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CVector3DAttribute : glitch::io::CNumbersAttribute {
    virtual ~CVector3DAttribute(); // slot +0x00 0x326e08
    virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x32649e
    virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321ba6
    virtual const wchar_t *getTypeString() const; // slot +0x108 0x321bb0
};
}}
SIZE_IS(glitch::io::CVector3DAttribute, 0x30);
