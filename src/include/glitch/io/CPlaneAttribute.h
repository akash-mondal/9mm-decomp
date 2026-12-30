#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"
#include "glitch/core/plane3d.h"

namespace glitch { namespace io {
// size 0x30
struct CPlaneAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CPlaneAttribute(const char *name, glitch::core::plane3df value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CPlaneAttribute(); // slot +0x00 0x3270c4
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321c6e
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321c78
};
}}
SIZE_IS(glitch::io::CPlaneAttribute, 0x30);
