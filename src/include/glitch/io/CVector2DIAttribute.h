#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CVector2DIAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CVector2DIAttribute(const char *name, const glitch::core::vector2di &value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CVector2DIAttribute(); // slot +0x00 0x326e94
    HEADER_INLINE virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x327798
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321bce
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321bd8
};
}}
SIZE_IS(glitch::io::CVector2DIAttribute, 0x30);
