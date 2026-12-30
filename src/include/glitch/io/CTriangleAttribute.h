#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CTriangleAttribute : glitch::io::CNumbersAttribute {
    HEADER_INLINE virtual ~CTriangleAttribute(); // slot +0x00 0x32710a
    HEADER_INLINE virtual glitch::core::plane3df getPlane(); // slot +0x74 0x324e94
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321c82
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321c8c

    HEADER_INLINE CTriangleAttribute(const char *, glitch::core::triangle3df, bool); // 0x3258a6
};
}}
SIZE_IS(glitch::io::CTriangleAttribute, 0x30);
