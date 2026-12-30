#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CBBoxAttribute : glitch::io::CNumbersAttribute {
    virtual ~CBBoxAttribute(); // slot +0x00 0x32707e
    virtual int getType() const; // slot +0x104 0x321c5a
    virtual int getTypeString() const; // slot +0x108 0x321c64
};
}}
SIZE_IS(glitch::io::CBBoxAttribute, 0x30);
