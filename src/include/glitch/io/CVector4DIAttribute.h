#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CVector4DIAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CVector4DIAttribute(const char *name, const glitch::core::vector4d<int> &value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CVector4DIAttribute(); // slot +0x00 0x326f20
    HEADER_INLINE virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x32788c
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321bf6
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321c00
};
}}
SIZE_IS(glitch::io::CVector4DIAttribute, 0x30);
