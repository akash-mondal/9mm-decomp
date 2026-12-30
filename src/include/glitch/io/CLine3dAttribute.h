#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CLine3dAttribute : glitch::io::CNumbersAttribute {
    virtual ~CLine3dAttribute(); // slot +0x00 0x327196
    virtual int getType() const; // slot +0x104 0x321caa
    virtual int getTypeString() const; // slot +0x108 0x321cb4
};
}}
SIZE_IS(glitch::io::CLine3dAttribute, 0x30);
