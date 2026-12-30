#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"
#include "glitch/core/line3d.h"

namespace glitch { namespace io {
// size 0x30
struct CLine3dAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CLine3dAttribute(const char *name, glitch::core::line3df value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CLine3dAttribute(); // slot +0x00 0x327196
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321caa
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321cb4
};
}}
SIZE_IS(glitch::io::CLine3dAttribute, 0x30);
