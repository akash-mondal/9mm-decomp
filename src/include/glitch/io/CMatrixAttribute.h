#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CMatrixAttribute : glitch::io::CNumbersAttribute {
    virtual ~CMatrixAttribute(); // slot +0x00 0x326ff2
    virtual glitch::core::quaternion getQuaternion(); // slot +0x40 0x322812
    virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321c32
    virtual const wchar_t *getTypeString() const; // slot +0x108 0x321c3c

    CMatrixAttribute(const char *, glitch::core::matrix4, bool); // 0x32676a
};
}}
SIZE_IS(glitch::io::CMatrixAttribute, 0x30);
