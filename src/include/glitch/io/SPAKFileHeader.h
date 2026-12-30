#pragma once
#include "std.h"
#include "fwd.h"

namespace glitch { namespace io {
// the start of a pak archive (Irrlicht 1.5)
struct SPAKFileHeader {
    char tag[4]; // +0x0
    int offset; // +0x4
    unsigned int length; // +0x8
};
}}
SIZE_IS(glitch::io::SPAKFileHeader, 0xC);
