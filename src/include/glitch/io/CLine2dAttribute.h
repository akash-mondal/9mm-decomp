#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"
#include "glitch/core/line2d.h"

namespace glitch { namespace io {
// size 0x30
struct CLine2dAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CLine2dAttribute(const char *name, glitch::core::line2df value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CLine2dAttribute(); // slot +0x00 0x327150
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321c96
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321ca0
};
}}
SIZE_IS(glitch::io::CLine2dAttribute, 0x30);
