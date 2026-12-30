#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CVector3DIAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CVector3DIAttribute(const char *name, const glitch::core::vector3di &value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CVector3DIAttribute(); // slot +0x00 0x326eda
    HEADER_INLINE virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x327a92
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321be2
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321bec
};
}}
SIZE_IS(glitch::io::CVector3DIAttribute, 0x30);
