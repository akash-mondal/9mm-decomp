#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"
#include "glitch/core/rect.h"

namespace glitch { namespace io {
// size 0x30
struct CRectAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CRectAttribute(const char *name, glitch::core::recti value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CRectAttribute(); // slot +0x00 0x326fac
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321c1e
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321c28
};
}}
SIZE_IS(glitch::io::CRectAttribute, 0x30);
