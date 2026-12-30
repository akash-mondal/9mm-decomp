#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"
#include "glitch/core/quaternion.h"

namespace glitch { namespace io {
// size 0x30
struct CQuaternionAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CQuaternionAttribute(const char *name, glitch::core::quaternion value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CQuaternionAttribute(); // slot +0x00 0x327038
    HEADER_INLINE virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x32732c
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321c46
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321c50
};
}}
SIZE_IS(glitch::io::CQuaternionAttribute, 0x30);
