#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CVector2DAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CVector2DAttribute(const char *name, const glitch::core::vector2df &value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CVector2DAttribute(); // slot +0x00 0x326dc2
    HEADER_INLINE virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x32692a
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321b92
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321b9c
};
}}
SIZE_IS(glitch::io::CVector2DAttribute, 0x30);
