#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CQuaternionAttribute : glitch::io::CNumbersAttribute {
    virtual ~CQuaternionAttribute(); // slot +0x00 0x327038
    virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x32732c
    virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321c46
    virtual const wchar_t *getTypeString() const; // slot +0x108 0x321c50
};
}}
SIZE_IS(glitch::io::CQuaternionAttribute, 0x30);
