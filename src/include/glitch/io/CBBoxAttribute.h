#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"
#include "glitch/core/aabbox3d.h"

namespace glitch { namespace io {
// size 0x30
struct CBBoxAttribute : glitch::io::CNumbersAttribute {
    FORCE_INLINE CBBoxAttribute(const char *name, glitch::core::aabbox3df value, bool userDefined) : CNumbersAttribute(name, value, userDefined) {}
    HEADER_INLINE virtual ~CBBoxAttribute(); // slot +0x00 0x32707e
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321c5a
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321c64
};
}}
SIZE_IS(glitch::io::CBBoxAttribute, 0x30);
