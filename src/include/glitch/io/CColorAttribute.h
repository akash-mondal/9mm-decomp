#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/CNumbersAttribute.h"

namespace glitch { namespace io {
// size 0x30
struct CColorAttribute : glitch::io::CNumbersAttribute {
    virtual ~CColorAttribute(); // slot +0x00 0x326d7c
    virtual int getInt(); // slot +0x0C 0x323f26
    virtual float getFloat(); // slot +0x10 0x323ecc
    virtual glitch::core::stringw getStringW(); // slot +0x20 0x326416
    virtual void setInt(int); // slot +0x88 0x3245b0
    virtual void setFloat(float); // slot +0x8C 0x321b64
    virtual void setString(const char *); // slot +0x90 0x323100
    virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321b7e
    virtual const wchar_t *getTypeString() const; // slot +0x108 0x321b88
};
}}
SIZE_IS(glitch::io::CColorAttribute, 0x30);
