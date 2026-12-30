#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CStringAttribute.h"

namespace glitch { namespace io {
// size 0x18
struct CBinaryAttribute : glitch::io::CStringAttribute {
    FORCE_INLINE CBinaryAttribute(const char *name, void *data, int size, bool userDefined = false) : CStringAttribute(name, data, size, userDefined) {}
    HEADER_INLINE virtual ~CBinaryAttribute(); // slot +0x00 0x327238
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321d3c
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321d46
};
}}
SIZE_IS(glitch::io::CBinaryAttribute, 0x18);
